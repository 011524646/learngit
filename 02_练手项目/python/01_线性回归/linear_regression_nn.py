import numpy as np
import torch
import torch.nn as nn

data = np.loadtxt("data/linreg.csv", delimiter=",", skiprows=1)
x = torch.tensor(data[:, 0], dtype=torch.float32).reshape(-1, 1)   # ⚠️ 要 reshape
y = torch.tensor(data[:, 1], dtype=torch.float32).reshape(-1, 1)

class LinReg(nn.Module):
    def __init__(self):
        super().__init__()                     # ⚠️ 必须第一行
        self.linear = nn.Linear(1, 1)

    def forward(self, x):
        return self.linear(x)

model = LinReg()
loss_fn = nn.MSELoss()
opt = torch.optim.SGD(model.parameters(), lr=0.02)   # ← 不用再手写 [w, b]

for i in range(3000):
    y_hat = model(x)          # ← 不是 model.forward(x)
    loss = loss_fn(y_hat, y)
    opt.zero_grad()
    loss.backward()
    opt.step()
    if i % 600 == 0:
        print(i, round(loss.item(), 6),
              round(model.linear.weight.item(), 4),
              round(model.linear.bias.item(), 4))

print(model.linear.weight.item(), model.linear.bias.item())