from pathlib import Path
import time
import torch
from torch import nn
from torch.utils.data import DataLoader, Subset
from torchvision import datasets, transforms
import argparse

ap = argparse.ArgumentParser()
ap.add_argument("--epochs", type=int, default=3)
ap.add_argument("--lr", type=float, default=1e-3)
ap.add_argument("--batch-size", type=int, default=64)
ap.add_argument("--ckpt", type=str, default="cifar_net.pt")
args = ap.parse_args()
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

tr_dl = DataLoader(Subset(train_ds, tr_idx),  batch_size=args.batch_size, shuffle=True)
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
opt = torch.optim.Adam(net.parameters(), lr=args.lr)
lossf = nn.CrossEntropyLoss()

# ---------- 4. 训练 ----------
EPOCHS = args.epochs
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
ckpt = Path(__file__).resolve().parent / args.ckpt
torch.save(net.state_dict(), str(ckpt))
print("saved:", ckpt)