import numpy as np
import torch
def loss(y_pred,y_true):
    return ((y_pred-y_true)**2/2).mean()
data = np.loadtxt("data/linreg.csv", delimiter=",", skiprows=1)
x, y = data[:, 0], data[:, 1]
print(x.shape, y.shape)      # (100,) (100,)
w=2 
b=1
y_pred=w*x+b
lr=0.05
for i in range(2000):
    w-=lr*(x*(y_pred-y)).mean()
    b-=lr*(y_pred-y).mean()
    y_pred=w*x+b
    if i % 200 == 0:
        print(i, loss(w*x+b, y))
    if loss(w*x+b, y) < 1e-6:  # ← 早停，加速
        break    
print(w,b)    