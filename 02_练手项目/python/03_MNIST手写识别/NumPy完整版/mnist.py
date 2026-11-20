import os

import numpy as np
from torchvision import datasets

INPUT_DIM = 784
HIDDEN_DIM = 128
NUM_CLASSES = 10
BATCH = 64
LR = 0.1
EPOCHS = 5


def relu(z):
    return np.maximum(z, 0)


def softmax(z):
    z = z - z.max(axis=1, keepdims=True)
    e = np.exp(z)
    return e / e.sum(axis=1, keepdims=True)


def evaluate(x, y):
    correct = 0
    for s in range(0, len(x), 1000):
        xb = x[s:s + 1000]
        yb = y[s:s + 1000]
        z1 = xb @ W1 + b1
        a1 = relu(z1)
        z2 = a1 @ W2 + b2
        p = softmax(z2)
        correct += (p.argmax(1) == yb).sum()
    return correct / len(x)


def augment(xb, rng):
    """训练时的数据增强：平移 / 加粗变细 / 亮度 / 随机擦除

    目的：让模型见过"手写"和"MNIST 印刷体"之间的差异。
    MNIST 四周有 4px 边距，所以平移 2px 不会把笔画卷掉。
    """
    X = xb.reshape(-1, 28, 28)

    dy, dx = rng.integers(-2, 3, size=2)          # 整批同一个平移，够用且快
    X = np.roll(X, (dy, dx), axis=(1, 2))

    if rng.random() < 0.5:                        # 3x3 膨胀 / 腐蚀
        up = np.roll(X, 1, axis=1)
        dn = np.roll(X, -1, axis=1)
        lf = np.roll(X, 1, axis=2)
        rt = np.roll(X, -1, axis=2)
        if rng.random() < 0.5:
            X = np.maximum.reduce([X, up, dn, lf, rt])   # 变粗
        else:
            X = np.minimum.reduce([X, up, dn, lf, rt])   # 变细

    X = X * rng.uniform(0.7, 1.3)                 # 笔压/亮度

    for i in range(X.shape[0]):                   # 随机擦除
        if rng.random() < 0.25:
            h, w = rng.integers(3, 7, size=2)
            y0 = rng.integers(0, 28 - h)
            x0 = rng.integers(0, 28 - w)
            X[i, y0:y0 + h, x0:x0 + w] = 0

    return np.clip(X, 0, 1).reshape(xb.shape)


train = datasets.MNIST('../data', train=True, download=True)
test = datasets.MNIST('../data', train=False, download=True)
x_train = train.data.numpy().reshape(-1, INPUT_DIM).astype('float32') / 255.0
y_train = train.targets.numpy()
x_test = test.data.numpy().reshape(-1, INPUT_DIM).astype('float32') / 255.0
y_test = test.targets.numpy()
print('train', x_train.shape, 'test', x_test.shape)

# He 初始化：std = sqrt(2 / fan_in)，让每层输出的方差保持在 1 附近
rng = np.random.default_rng(0)
W1 = rng.normal(0, np.sqrt(2 / INPUT_DIM), (INPUT_DIM, HIDDEN_DIM)).astype('float32')
W2 = rng.normal(0, np.sqrt(2 / HIDDEN_DIM), (HIDDEN_DIM, NUM_CLASSES)).astype('float32')
b1 = np.zeros(HIDDEN_DIM)
b2 = np.zeros(NUM_CLASSES)

hist_loss, hist_acc = [], []

for epoch in range(EPOCHS):
    idx = rng.permutation(len(x_train))
    total = 0
    for start in range(0, len(x_train), BATCH):
        xb = x_train[idx[start:start + BATCH]]
        yb = y_train[idx[start:start + BATCH]]
        B = xb.shape[0]                 # 最后一批不是 64
        xb = augment(xb, rng)           # 训练时增强；评估时不增强

        # ---- 前向 ----
        z1 = xb @ W1 + b1
        a1 = relu(z1)
        z2 = a1 @ W2 + b2
        p = softmax(z2)
        loss = -np.log(p[np.arange(B), yb] + 1e-12).mean()

        # ---- 反向（1/B 只在 dZ2 里除一次）----
        dZ2 = p.copy()
        dZ2[np.arange(B), yb] -= 1      # 等价于减去 onehot
        dZ2 /= B
        dW2 = a1.T @ dZ2
        db2 = dZ2.sum(0)
        dA1 = dZ2 @ W2.T
        dZ1 = dA1 * (z1 > 0)            # ReLU 的导数看 z1
        dW1 = xb.T @ dZ1
        db1 = dZ1.sum(0)

        # ---- 更新 ----
        W1 -= LR * dW1
        b1 -= LR * db1
        W2 -= LR * dW2
        b2 -= LR * db2
        total += loss * B

    hist_loss.append(float(total / len(x_train)))
    hist_acc.append(float(evaluate(x_test, y_test)))
    print(epoch, round(hist_loss[-1], 4), round(hist_acc[-1], 4))

# 存权重，给 gui.py 用
np.savez(os.environ.get('MNIST_WEIGHTS', 'model.npz'), W1=W1, b1=b1, W2=W2, b2=b2)
print('saved weights -> model.npz')

# ---------------- 画曲线 ----------------
import matplotlib
matplotlib.use('Agg')               # 不弹窗，直接存文件
import matplotlib.pyplot as plt

fig, ax1 = plt.subplots(figsize=(6, 4))
ax1.plot(hist_loss, 'o-', color='tab:blue')
ax1.set_xlabel('epoch')
ax1.set_ylabel('train loss', color='tab:blue')
ax1.tick_params(axis='y', labelcolor='tab:blue')

ax2 = ax1.twinx()
ax2.plot(hist_acc, 's--', color='tab:red')
ax2.set_ylabel('test accuracy', color='tab:red')
ax2.tick_params(axis='y', labelcolor='tab:red')

ax1.set_title('MNIST MLP (784-128-10)')
fig.tight_layout()
fig.savefig(os.environ.get('MLP_FIG', 'mlp_curve.png'), dpi=150)
print('saved curve -> mlp_curve.png')
