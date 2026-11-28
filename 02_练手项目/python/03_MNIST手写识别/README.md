# MNIST 手写数字识别

四个逐步深入的版本，共用 `data/MNIST` 本地缓存。

| 文件 / 目录 | 版本 | 练习重点 |
|---|---|---|
| `mnist.py` | NumPy 基础版 | 前向、softmax、反向传播、SGD 全手写 |
| `NumPy完整版/` | NumPy 完整版 | 两层 MLP、初始化对比、训练曲线、Tkinter 画板 |
| `mnist_mlp.py` | PyTorch 版 | 用框架实现同一网络，对照自动求导与手写梯度 |
| `mnist-cnn.py` | CNN（手搓，只用 autograd） | im2col 卷积、池化、交叉熵、手写 SGD |
| `CNN画板/` | CNN 版画板 | 加载 `cnn_weights.pt`，实时识别 |

## 结果

| 模型 | 测试集准确率 | 备注 |
|---|---|---|
| NumPy MLP | 96.8% | 784-128-10，手推反向 |
| PyTorch MLP | 96.8% | 与上者同结构 |
| CNN（两层卷积） | **97.1%** | 3 epoch，SGD lr=0.02，无增强 |

CNN 训练时第 2、3 个 epoch 已基本收敛（97.14% → 97.07%），想再高可以加数据增强、lr 衰减或多训几轮。

## 运行

NumPy 基础版：

    cd .\02_练手项目\python\03_MNIST手写识别
    py mnist.py

NumPy 完整版（先训练，再开画板）：

    cd .\02_练手项目\python\03_MNIST手写识别\NumPy完整版
    py mnist.py
    py gui.py

PyTorch MLP：

    cd .\02_练手项目\python\03_MNIST手写识别
    py mnist_mlp.py

CNN 训练 + 画板：

    cd .\02_练手项目\python\03_MNIST手写识别
    py mnist-cnn.py            # 生成 cnn_weights.pt
    cd CNN画板
    py gui.py

`CNN画板/gui.py` 默认读取 `../cnn_weights.pt`，也可以用环境变量 `CNN_WEIGHTS` 指定别的路径。

## CNN 的结构

    conv(1→16, 5×5) → ReLU → pool(2)      # 28 → 24 → 12
    conv(16→32, 5×5) → ReLU → pool(2)     # 12 → 8  → 4
    flatten(512) → fc(512→128) → ReLU → fc(128→10)

- 卷积用 im2col 实现：`unfold` 摊出窗口 → `permute + reshape` 排成列 → 一次矩阵乘
- 池化用 `reshape + amax`，反向只回传给窗口内最大值
- 损失手写：`logsumexp` 得 log_softmax，再取正确类求平均
- 优化器手写：`p -= lr * p.grad`，更新时用 `torch.no_grad()`

## 几个坑

1. **必须分批**：把 60000 张一次性送进卷积，第一层的中间矩阵就有 3.4GB，直接爆内存
2. **permute 的顺序**决定成败：`(0,2,3,1,4,5)` 错一位，shape 还对但结果全错
3. **梯度要清零**：PyTorch 的 `.grad` 是累加的，不清零会叠上一批
4. **预处理要和训练一致**：画板上的数字要裁到包围盒、缩放到 20×20、贴到 28×28 中心，否则模型认不出

## 数据

`data/MNIST/raw/` 下是官方 idx 文件，首次运行脚本时会自动下载（已缓存则直接读取）。
