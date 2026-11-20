# MNIST 手写数字识别

这里保留了三个逐步深入的版本，共用 `data/MNIST`：

| 文件或目录 | 版本 | 练习重点 |
|---|---|---|
| `mnist.py` | NumPy 基础版 | 先把前向传播、softmax、反向传播和 SGD 跑通 |
| `NumPy完整版/` | NumPy 完整版 | 两层 MLP、初始化对比、训练曲线和 Tkinter 手写画板 |
| `mnist_mlp.py` | PyTorch 版 | 用框架实现相同网络，对比自动求导和手写梯度 |

## 运行

NumPy 基础版：

```powershell
cd .\02_练手项目\python\03_MNIST手写识别
py mnist.py
```

NumPy 完整版：

```powershell
cd .\02_练手项目\python\03_MNIST手写识别\NumPy完整版
py mnist.py
py gui.py
```

PyTorch 版：

```powershell
cd .\02_练手项目\python\03_MNIST手写识别
py mnist_mlp.py
```

完整版需要先生成 `model.npz`，再运行 `gui.py`。数据集已放在上级目录的 `data/MNIST`，脚本会直接读取本地缓存。
