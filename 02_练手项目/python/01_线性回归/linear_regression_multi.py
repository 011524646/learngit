import torch
import numpy as np
data = np.loadtxt("data/linreg_multi.csv", delimiter=",", skiprows=1)
a,b,c,d,e = data[:, 0], data[:, 1],data[:, 2], data[:, 3],data[:, 4]
x_1=torch.tensor(a,dtype=torch.float32)
x_2=torch.tensor(b,dtype=torch.float32)
x_3=torch.tensor(c,dtype=torch.float32)
x_4=torch.tensor(d,dtype=torch.float32)
y=torch.tensor(e,dtype=torch.float32)
w_=torch.tensor([2.0,3.0,4.0,2.0],requires_grad=True)
b_=torch.tensor(2.0,requires_grad=True)
lr=0.01
for i in range(3000):
    X = torch.stack([x_1, x_2, x_3, x_4], dim=1)
    Z = (X - X.mean(0)) / X.std(0)
    Y_pred = Z @ w_ + b_                    # ← Z 是标准化的 X
    loss = ((Y_pred - y) ** 2).mean()
    if w_.grad is not None:
        w_.grad.zero_()
    if b_.grad is not None:
        b_.grad.zero_()
    loss.mean().backward()    
    with torch.no_grad():          
        w_ -= lr * w_.grad          
        b_ -= lr * b_.grad
    if(i%300==0):
        print(i,loss,w_,b_)
w_test=torch.tensor([2.0,3.0,4.0,2.0],requires_grad=True)
b_test=torch.tensor(2.0,requires_grad=True)
for i in range(23000):
    X_test = torch.stack([x_1, x_2, x_3, x_4], dim=1)
    Y_pred_test = X_test @ w_test + b_test                    
    loss = ((Y_pred_test - y) ** 2).mean()
    if w_test.grad is not None:
        w_test.grad.zero_()
    if b_test.grad is not None:
        b_test.grad.zero_()
    loss.mean().backward()    
    with torch.no_grad():          
        w_test -= lr * w_test.grad          
        b_test -= lr * b_test.grad
    if(i%300==0):
        print(i,loss,w_test,b_test)
mu = X.mean(axis=0)      
sd = X.std(axis=0)  
print(w_,b_)    
w_t=w_/sd
b_t = b_ - (mu * w_t).sum()
print(torch.allclose(Z @ w_ + b_, X @ w_t + b_t))
print(w_t,'\n',b_t)
print(w_test,'\n',b_test)