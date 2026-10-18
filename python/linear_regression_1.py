import torch
import numpy as np
data = np.loadtxt("data/linreg.csv", delimiter=",", skiprows=1)
a, b = data[:, 0], data[:, 1]
x=torch.tensor(a,dtype=torch.float32)
y=torch.tensor(b,dtype=torch.float32)
w = torch.tensor(2.0, requires_grad=True)
b = torch.tensor(3.0, requires_grad=True)
lr=0.02
for i in range(3000):
    y_pred=w*x+b
    loss=(y_pred-y)**2
    if w.grad is not None:
        w.grad.zero_()
    if b.grad is not None:
        b.grad.zero_()
    loss.mean().backward()    
    with torch.no_grad():          
        w -= lr * w.grad          
        b -= lr * b.grad
    if(i%300==0):
        print(i,loss,w,b)  
print(w,b)    