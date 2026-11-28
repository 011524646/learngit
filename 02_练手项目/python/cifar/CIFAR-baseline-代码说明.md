# CIFAR-10 baseline：完整代码逐段说明

> 对应周计划「第 11 周 · CIFAR 降级闭环」
> 目标：能跑、能复现、能讲清楚每一行在干什么。不追 SOTA。

---

## 0. 完整代码（可直接运行）

保存为 `CIFAR.py`，与 `data/` 同级。

```python
from pathlib import Path
import time

import torch
from torch import nn
from torch.utils.data import DataLoader, Subset
from torchvision import datasets, transforms

# ---------- 1. 数据 ----------
DATA = str(Path(__file__).resolve().parent / "data")

tf = transforms.Compose([
    transforms.ToTensor(),
    transforms.Normalize((0.4914, 0.4822, 0.4465),
                         (0.2470, 0.2435, 0.2616)),
])

train_ds = datasets.CIFAR10(root=DATA, train=True, download=False, transform=tf)
test_ds = datasets.CIFAR10(root=DATA, train=False, download=False, transform=tf)

# 从训练集里切 5000 张做验证，官方 test 留到最后
g = torch.Generator().manual_seed(0)
idx = torch.randperm(len(train_ds), generator=g)
val_idx, tr_idx = idx[:5000], idx[5000:]

tr_dl = DataLoader(Subset(train_ds, tr_idx), batch_size=64, shuffle=True)
va_dl = DataLoader(Subset(train_ds, val_idx), batch_size=256)


# ---------- 2. 模型 ----------
class Net(nn.Module):
    def __init__(self):
        super().__init__()
        self.conv1 = nn.Conv2d(3, 32, 3, padding=1)
        self.conv2 = nn.Conv2d(32, 64, 3, padding=1)
        self.pool = nn.MaxPool2d(2)
        self.fc = nn.Linear(64 * 8 * 8, 10)

    def forward(self, x):
        x = self.pool(torch.relu(self.conv1(x)))   # [B, 32, 16, 16]
        x = self.pool(torch.relu(self.conv2(x)))   # [B, 64,  8,  8]
        x = x.flatten(1)                           # [B, 4096]
        return self.fc(x)                          # [B, 10]


# ---------- 3. 训练准备 ----------
device = "cuda" if torch.cuda.is_available() else "cpu"
net = Net().to(device)
opt = torch.optim.Adam(net.parameters(), lr=1e-3)
lossf = nn.CrossEntropyLoss()

# ---------- 4. 训练 ----------
EPOCHS = 3
for ep in range(EPOCHS):
    # ---- 训练 ----
    net.train()
    t0 = time.time()
    tot, cor, ls = 0, 0, 0.0
    for xb, yb in tr_dl:
        xb, yb = xb.to(device), yb.to(device)   # 数据搬到和模型同一个设备
        opt.zero_grad()                          # 0. 清上一步的梯度
        out = net(xb)                            # 1. 前向
        loss = lossf(out, yb)                    # 2. 算 loss
        loss.backward()                          # 3. 反向
        opt.step()                               # 4. 更新参数
        ls += loss.item() * xb.size(0)           # 按样本数加权累加
        cor += (out.argmax(1) == yb).sum().item()
        tot += xb.size(0)

    # ---- 验证 ----
    net.eval()
    vtot, vcor = 0, 0
    with torch.no_grad():                        # 验证不需要建计算图
        for xb, yb in va_dl:
            out = net(xb.to(device))
            vcor += (out.argmax(1) == yb.to(device)).sum().item()
            vtot += xb.size(0)

    print(f"ep {ep} loss {ls/tot:.4f} train {cor/tot:.4f} "
          f"val {vcor/vtot:.4f} {time.time()-t0:.0f}s")

# ---------- 5. 保存 ----------
ckpt = Path(__file__).resolve().parent / "cifar_net.pt"
torch.save(net.state_dict(), str(ckpt))
print("saved:", ckpt)
```

---

## 1. 先记住一件事：四步主干

任何 PyTorch 训练都是这四步，其余全是填空题。

| 步骤 | 代码 | 作用 |
|---|---|---|
| 前向 | `out = net(xb)` | 把数据喂进网络，同时记下计算图 |
| loss | `loss = lossf(out, yb)` | 算错多少 |
| 反向 | `loss.backward()` | 沿计算图把梯度倒推回每个参数 |
| 更新 | `opt.step()` | 按梯度改参数 |

`opt.zero_grad()` 是第 0 步，不在主干里，但缺了梯度会累加。

**前向不是某个关键字，`net(xb)` 就是前向。** 它内部会走 `nn.Module.__call__` → 你写的 `Net.forward`。

---

## 2. 双层循环：epoch 和 batch

```
for ep in range(3):          ← 外层：epoch，把整个训练集过一遍算一个 epoch
    for xb, yb in tr_dl:     ← 内层：batch，每次取 64 张
```

一次 epoch = 703 次参数更新（45000 / 64）。
3 个 epoch = 2109 次更新。

**这里是两个不同的计数单位，混了就全乱。**
之前 100 张过拟合那段的 `range(200)` 是 200 个 step，等价于"同一批数据反复用 200 次"，不是 200 个 epoch。

---

## 3. 统计变量为什么在循环外

```python
tot, cor, ls = 0, 0, 0.0      # ← 每个 epoch 开始前清零
for xb, yb in tr_dl:
    ls += ...                  # ← 循环里累加
```

这三个是"整个 epoch 的累计量"，所以要在 epoch 开始前重置、在 batch 循环里累加、在 ep 结束后才除。
写进内层循环里，就变成每批次重置，最后一次的值等于最后一个 batch 的值。

`ls += loss.item() * xb.size(0)` 里的乘法是**按样本数加权**：
最后一个 batch 可能只有 32 张，不加权会把平均值拉偏。

---

## 4. 验证为什么套 `torch.no_grad()`

验证只需要结果，不需要梯度。不套的话 PyTorch 会一边算一边建计算图，白吃显存、白花时间。

注意：`with torch.no_grad()` 里**不能**写 `backward()`，因为图没建。

---

## 5. 为什么必须重新 `net = Net()`

这是本项目最容易踩的坑。

刚才那 100 张过拟合的 `net`，已经把那 100 张背到 loss = 0.0001 了。
如果 baseline 接着用它，等于让一个已经背熟答案的模型去学新数据，**结果没有任何参考价值**。

规则：**换数据分布 = 换模型。** 看到 `net = Net()` 不要觉得多余，它是重开一局。

---

## 6. `Subset` 是什么

`Subset(dataset, indices)` 不复制数据，只是给原数据集套一个"只准访问这些下标"的视图。

好处：
- 不占额外内存（CIFAR 训练集在内存里已经是 150MB）
- `transform` 依然生效
- 可以给同一份数据切出 train / val 两份

官方 `test_ds`（1 万张）**不要**拿来当验证集。验证集参与调参，测试集只能看一次，混用等于考前看了答案。

---

## 7. 五个高频报错

| 报错 | 原因 |
|---|---|
| `NotImplementedError` | `forward` 缩进错了，跑到类外面 |
| `'super' object has no attribute 'init'` | `super().__init__()` 少下划线 |
| `Expected all tensors to be on the same device` | 忘了 `.to(device)` |
| `mat1 and mat2 shapes cannot be multiplied` | `nn.Linear` 的输入维和实际 flatten 后对不上 |
| loss 一直 2.3 不动 | 没 `zero_grad`，或标签/归一化错 |
| `open file failed with error code: 5` | 保存路径含中文却用了相对路径，见第 8 节 |

---

## 8. 中文路径的坑（这条很关键）

你的项目路径是 `02_练手项目`，含中文。PyTorch 在 Windows 上保存文件时，底层用的是 C++ 的文件写入器，**不认非 ASCII 路径**。

所以：

```python
torch.save(net.state_dict(), "cifar_net.pt")        # ❌ 报 RuntimeError: open file failed with error code: 5
torch.save(net.state_dict(), str(ckpt))              # ✅ ckpt 是绝对路径
```

原因：写相对路径时，PyTorch 把 `"cifar_net.pt"` 交给 C++ 层，C++ 层拿当前工作目录去拼，而当前目录里有中文，它处理不了。

写**绝对路径**时，Python 那层先做 ASCII 编码检查，发现编不了，就退回用 Python 的 `open()`，`open()` 认中文，就成功了。

同样的坑也会出现在 `torch.load`、`model.load_state_dict` 的路径上。**规矩：涉及文件路径的地方，一律用 `Path(__file__).parent / "..."` 拼绝对路径。**

---

## 9. 预期结果

- 3 个 epoch 后，val 大概在 **65–70%**（实测 68.2%）
- 低于 60%：有问题（查 device、查 label、查归一化）
- 高于 75%：这个结构到头了，想再高得换网络或加增强
- 一个 epoch 用时：5070 Ti 实测 **6 秒**。第一个 epoch 是 18 秒——多出来的部分是 CUDA 初始化 + 数据首次加载，**做 benchmark 时要把第一次排除**

---

## 10. 这一版刻意没做的

- ❌ 数据增强（随机裁剪/翻转）
- ❌ BatchNorm / Dropout
- ❌ 学习率调度
- ❌ TensorBoard
- ❌ argparse
- ❌ 混淆矩阵

按周计划，这些要么推假期，要么下一阶段。**先把闭环跑通，再谈优化。**
