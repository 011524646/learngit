# -*- coding: utf-8 -*-
"""最小训练骨架：没有数据加载、没有统计，只有训练的 6 步。
运行：py projects/python/minimal_demo.py
"""
import torch
import torch.nn as nn

# 1. 模型：4 维输入 -> 8 维隐藏 -> 3 类输出
model = nn.Sequential(
    nn.Linear(4, 8),
    nn.ReLU(),
    nn.Linear(8, 3),
)

# 2. 造两个假样本（真实项目里这两行由 DataLoader 提供）
x = torch.randn(2, 4)          # 2 个样本，每个 4 个特征
y = torch.tensor([0, 2])       # 标签：第 1 个是类别 0，第 2 个是类别 2

# 3. 损失函数 + 优化器
loss_fn = nn.CrossEntropyLoss()
opt = torch.optim.SGD(model.parameters(), lr=0.1)

for step in range(50):
    logits = model(x)              # 前向：x -> 3 个分数
    loss = loss_fn(logits, y)      # 算损失：一个数

    opt.zero_grad()                # 清梯度
    loss.backward()                # 反传：填每个参数的 .grad
    opt.step()                     # 更新参数

    if step % 10 == 0:
        print(f'step {step:2d}  loss {loss.item():.4f}')
