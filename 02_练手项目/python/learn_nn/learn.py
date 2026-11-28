import torch.nn as nn
import torch.nn.functional as F
import torch
import numpy as np

data = np.loadtxt("D:/project/dsh/projects/02_练手项目/python/learn_nn/data/linreg.csv", delimiter=",", skiprows=1)
x = torch.tensor(data[:, 0], dtype=torch.float32).reshape(-1, 1)   # ⚠️ 要 reshape
y = torch.tensor(data[:, 1], dtype=torch.float32).reshape(-1, 1)

class linear_regression(nn.Module):
    def __init__(self):
        super().__init__()
        self.linear = nn.Linear(1, 1)

    def forward(self,x):
        return self.linear(x)

linreg=linear_regression()
loss_fn = nn.MSELoss()
opt = torch.optim.SGD(linreg.parameters(), lr=0.02)

for i in range(2000):
    y_hat = linreg(x)        
    loss = loss_fn(y_hat, y)
    opt.zero_grad()
    loss.backward()
    opt.step()
    if i % 600 == 0:
        print(i, round(loss.item(), 6),
            round(linreg.linear.weight.item(), 4),
            round(linreg.linear.bias.item(), 4))
print(linreg.linear.weight.item(), linreg.linear.bias.item())