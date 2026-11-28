import argparse
import time
import numpy as np
from torchvision import datasets
def relu(z):
    return np.maximum(z, 0)
def softmax(z):
    z = z - z.max(axis=1, keepdims=True)
    e = np.exp(z)
    return e / e.sum(axis=1, keepdims=True)
def evaluate(x, y):
    correct = 0
    for s in range(0, len(x), 1000):
        xb = x[s:s+1000]; yb = y[s:s+1000]
        z1 = xb @ W1 + b1
        a1 = relu(z1)
        z2 = a1 @ W2 + b2
        p = softmax(z2)
        correct += (p.argmax(1) == yb).sum()
    return correct / len(x)
train = datasets.MNIST('../data', train=True, download=True)
test = datasets.MNIST('../data', train=False, download=True)
x_train = train.data.numpy().reshape(-1, 28 * 28).astype('float32') / 255.0
y_train = train.targets.numpy()
x_test = test.data.numpy().reshape(-1, 28 * 28).astype('float32') / 255.0
y_test = test.targets.numpy()
print(x_test.shape,'\n',y_test.shape)
print(x_train.shape,'\n',y_train.shape)



rng = np.random.default_rng(0)
W1 = rng.normal(0, np.sqrt(2/784), (784,128)).astype('float32')
W2 = rng.normal(0, np.sqrt(2/128), (128,10)).astype('float32')
#W1 = rng.normal(0, 0.01, (784, 128)).astype('float32')
#W2 = rng.normal(0, 0.01, (128, 10)).astype('float32')
b1=np.zeros((128,))
b2=np.zeros((10,))



lr=0.1
batch=64
xb = x_train[:64]
yb = y_train[:64]
B = xb.shape[0]

hist_loss, hist_acc = [], []

for epoch in range(5):
    idx = rng.permutation(len(x_train))
    total = 0
    for start in range(0, len(x_train), batch):
        xb = x_train[idx[start:start+batch]]
        yb = y_train[idx[start:start+batch]]
        B = xb.shape[0]

        z1 = xb @ W1 + b1; a1 = relu(z1)
        z2 = a1 @ W2 + b2; p = softmax(z2)
        loss = -np.log(p[np.arange(B), yb] + 1e-12).mean()

        dZ2 = p.copy(); dZ2[np.arange(B), yb] -= 1; dZ2 /= B
        dW2 = a1.T @ dZ2; db2 = dZ2.sum(0)
        dA1 = dZ2 @ W2.T; dZ1 = dA1 * (z1 > 0)
        dW1 = xb.T @ dZ1; db1 = dZ1.sum(0)

        W1 -= lr*dW1; b1 -= lr*db1
        W2 -= lr*dW2; b2 -= lr*db2
        total += loss * B

    hist_loss.append(float(total / len(x_train)))
    hist_acc.append(float(evaluate(x_test, y_test)))
    print(epoch, round(hist_loss[-1], 4), round(hist_acc[-1], 4))

# ---------------- 画曲线 ----------------
import matplotlib
matplotlib.use('Agg')            # 不弹窗，直接存文件
import matplotlib.pyplot as plt
import os

fig, ax1 = plt.subplots(figsize=(6, 4))
ax1.plot(hist_loss, 'o-', color='tab:blue', label='train loss')
ax1.set_xlabel('epoch')
ax1.set_ylabel('train loss', color='tab:blue')
ax1.tick_params(axis='y', labelcolor='tab:blue')

ax2 = ax1.twinx()
ax2.plot(hist_acc, 's--', color='tab:red', label='test accuracy')
ax2.set_ylabel('test accuracy', color='tab:red')
ax2.tick_params(axis='y', labelcolor='tab:red')

ax1.set_title('MNIST MLP (784-128-10)')
fig.tight_layout()
fig.savefig(os.environ.get('MLP_FIG', 'mlp_curve.png'), dpi=150)
print('saved curve')
