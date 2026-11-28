# CIFAR-10 图像分类（练手项目）

两层卷积的小网络，PyTorch 实现。目标不是刷分，是走完一个完整项目的全流程：
数据管道 → 训练 → 评估 → 混淆矩阵 → 命令行参数化。

## 环境

- Python 3.14
- PyTorch 2.14.1 + CUDA 13.0
- GPU：RTX 5070 Ti Laptop

## 项目结构

```
CIFAR.py              训练脚本
eval.py               评估脚本（准确率 + 混淆矩阵）
cifar_net.pt          训练好的权重
data/                 CIFAR-10 数据
confusion_matrix.png  评估生成的混淆矩阵
```

## 数据准备

CIFAR-10，5 万张训练 / 1 万张测试，10 个类别。

数据放在脚本同级的 `data/` 目录下。首次运行需要把 `download=False` 改成 `True`
让 torchvision 自己下载，或者手动把 `cifar-10-batches-py` 放进去。

训练集里切了 5000 张做验证，官方测试集留到最后评估。

## 训练

```
py CIFAR.py --epochs 3 --lr 1e-3 --batch-size 64
```

| 参数 | 默认值 | 说明 |
|---|---|---|
| `--epochs` | 3 | 训练轮数 |
| `--lr` | 1e-3 | 学习率 |
| `--batch-size` | 64 | 批大小 |
| `--ckpt` | cifar_net.pt | 权重文件名 |

## 评估

```
py eval.py
```

输出总准确率和每一类的准确率，同时生成 `confusion_matrix.png`。

## 结果

- test 准确率：**68.25%**（6825 / 10000）
- train 准确率：71.1%
- val 准确率：68.2%
- 单 epoch 耗时：约 6 秒（5070 Ti，batch 64）

各类准确率：

```
airplane     0.870    automobile   0.790    truck        0.766
horse        0.745    frog         0.732    ship         0.711
bird         0.617    dog          0.552    cat          0.529
deer         0.513
```

## 混淆矩阵

![confusion matrix](confusion_matrix.png)

主要混淆对：cat↔dog（198 / 149）、deer→bird（152）、ship→airplane（172）。
这些是 CIFAR-10 本身的难点，不是实现问题。

## 限制

- 只训 3 epoch，明显欠拟合
- 没做数据增强（随机裁剪、水平翻转）
- 没有学习率调度
- 网络只有两层卷积，容量小
- 单卡单进程，没用混合精度

## 后续可以做

- 加数据增强重训，看能到多少
- 换 ResNet-18 做对比
- 加 CosineAnnealing 学习率调度
- 上 TensorBoard 做多实验对比
