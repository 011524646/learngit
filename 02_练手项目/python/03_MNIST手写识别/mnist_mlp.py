# -*- coding: utf-8 -*-
"""MNIST + MLP 最小可跑通版本（PyTorch）

预期：3 个 epoch，测试集准确率约 97%
运行：在本目录执行 py mnist_mlp.py
首次运行会自动下载 MNIST（~11 MB）到 ../data
"""
import torch
import torch.nn as nn
from torch.utils.data import DataLoader
from torchvision import datasets, transforms

BATCH = 64
LR = 1e-3
EPOCHS = 3
DEVICE = 'cuda' if torch.cuda.is_available() else 'cpu'


def main():
    tf = transforms.Compose([
        transforms.ToTensor(),                      # [0,255]->[0,1]，HWC->CHW
        transforms.Normalize((0.1307,), (0.3081,)),  # MNIST 全局均值/标准差
    ])

    train_set = datasets.MNIST('../data', train=True, download=True, transform=tf)
    test_set = datasets.MNIST('../data', train=False, download=True, transform=tf)

    train_loader = DataLoader(train_set, batch_size=BATCH, shuffle=True)
    test_loader = DataLoader(test_set, batch_size=256, shuffle=False)

    model = nn.Sequential(
        nn.Flatten(),                   # (N,1,28,28) -> (N,784)
        nn.Linear(784, 512), nn.ReLU(),
        nn.Linear(512, 10),             # 输出 10 个 logits，不是概率
    ).to(DEVICE)

    loss_fn = nn.CrossEntropyLoss()     # 内部自带 log_softmax
    opt = torch.optim.Adam(model.parameters(), lr=LR)

    for epoch in range(1, EPOCHS + 1):
        # ---- 训练 ----
        model.train()
        total = correct = 0
        run_loss = 0.0
        for x, y in train_loader:
            x, y = x.to(DEVICE), y.to(DEVICE)
            logits = model(x)
            loss = loss_fn(logits, y)

            opt.zero_grad()             # 梯度是累加的，必须先清
            loss.backward()
            opt.step()

            run_loss += loss.item() * y.size(0)
            correct += (logits.argmax(1) == y).sum().item()
            total += y.size(0)

        print(f'epoch {epoch} | train loss {run_loss / total:.4f} '
              f'| train acc {correct / total:.4f}')

        # ---- 测试 ----
        model.eval()
        total = correct = 0
        with torch.no_grad():
            for x, y in test_loader:
                x, y = x.to(DEVICE), y.to(DEVICE)
                correct += (model(x).argmax(1) == y).sum().item()
                total += y.size(0)
        print(f'          test  acc {correct / total:.4f}')


if __name__ == '__main__':
    main()
