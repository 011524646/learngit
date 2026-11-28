import math
import time

import torch
import torch.nn.functional as F
from torchvision import datasets


# ---------------- 算子 ----------------

def maxpool2(x):
    """2x2、步长 2、不重叠"""
    B, C, H, W = x.shape
    x = x[:, :, :H // 2 * 2, :W // 2 * 2]      # 裁成偶数
    x = x.reshape(B, C, H // 2, 2, W // 2, 2)
    return x.amax(dim=(3, 5))


def relu(x):
    return x.clamp_min(0)


def shift(x, s=2):
    """随机平移 0..2s 像素（补零再裁），防止画板位置偏移导致误判"""
    x = F.pad(x, (s, s, s, s))
    B = x.shape[0]
    out = torch.empty(B, x.shape[1], 28, 28)
    for i in range(B):
        dx = torch.randint(0, 2 * s + 1, (1,)).item()
        dy = torch.randint(0, 2 * s + 1, (1,)).item()
        out[i] = x[i, :, dy:dy + 28, dx:dx + 28]
    return out


def conv2d(x, w, b=None, stride=1, padding=0):
    B, C, H, W = x.shape
    O, Cw, kH, kW = w.shape
    assert C == Cw, (C, Cw)
    if padding:
        x = F.pad(x, (padding,) * 4)
        H, W = H + 2 * padding, W + 2 * padding
    Ho = (H - kH) // stride + 1
    Wo = (W - kW) // stride + 1
    cols = x.unfold(2, kH, stride).unfold(3, kW, stride)          # (B,C,Ho,Wo,kH,kW)
    cols = cols.permute(0, 2, 3, 1, 4, 5).reshape(B, Ho * Wo, C * kH * kW)
    out = cols @ w.reshape(O, -1).t()                              # (B,Ho*Wo,O)
    out = out.reshape(B, Ho, Wo, O).permute(0, 3, 1, 2)            # (B,O,Ho,Wo)
    if b is not None:
        out = out + b.view(1, -1, 1, 1)
    return out


# ---------------- 网络 ----------------

def forward(x):
    h = relu(conv2d(x, W1, b1))        # 64,16,24,24
    h = maxpool2(h)                    # 64,16,12,12
    h = relu(conv2d(h, W2, b2))        # 64,32,8,8
    h = maxpool2(h)                    # 64,32,4,4
    h = h.reshape(h.shape[0], -1)      # 64,512
    h = relu(h @ W3 + b3)              # 64,128
    return h @ W4 + b4                 # 64,10


def cross_entropy(logits, y):
    logp = logits - torch.logsumexp(logits, dim=1, keepdim=True)
    return -logp[torch.arange(y.shape[0]), y].mean()


# ---------------- 数据 ----------------

train = datasets.MNIST('data', train=True, download=True)
test = datasets.MNIST('data', train=False, download=True)
X = (train.data.float() / 255.0).unsqueeze(1)      # (60000,1,28,28)
Y = train.targets
Xt = (test.data.float() / 255.0).unsqueeze(1)      # (10000,1,28,28)
Yt = test.targets

# ---------------- 参数 ----------------

def kaiming(shape, fan_in):
    return (torch.randn(*shape) * math.sqrt(2.0 / fan_in)).requires_grad_()


W1 = kaiming((16, 1, 5, 5), 25);        b1 = torch.zeros(16, requires_grad=True)
W2 = kaiming((32, 16, 5, 5), 16 * 25);  b2 = torch.zeros(32, requires_grad=True)
W3 = kaiming((512, 128), 512);          b3 = torch.zeros(128, requires_grad=True)
W4 = kaiming((128, 10), 128);           b4 = torch.zeros(10, requires_grad=True)
PARAMS = [W1, b1, W2, b2, W3, b3, W4, b4]


@torch.no_grad()
def accuracy(x, y, bs=512):
    correct = 0
    for i in range(0, x.shape[0], bs):
        logits = forward(x[i:i + bs])
        correct += (logits.argmax(1) == y[i:i + bs]).sum().item()
    return correct / x.shape[0]


# ---------------- 训练 ----------------

EPOCHS, BS, LR = 3, 64, 0.02
n = X.shape[0]

# 先跑一个 batch 自检
logits = forward(X[:64])
print('logits', tuple(logits.shape), 'loss', round(cross_entropy(logits, Y[:64]).item(), 4))

t0 = time.time()
for ep in range(1, EPOCHS + 1):
    perm = torch.randperm(n)
    running = 0.0
    for i in range(0, n, BS):
        idx = perm[i:i + BS]
        logits = forward(shift(X[idx]))
        loss = cross_entropy(logits, Y[idx])

        for p in PARAMS:
            if p.grad is not None:
                p.grad.zero_()
        loss.backward()
        with torch.no_grad():
            for p in PARAMS:
                p -= LR * p.grad

        running += loss.item() * idx.shape[0]
        if (i // BS) % 200 == 0:
            print(f'  ep{ep} [{i}/{n}] loss={loss.item():.4f}')

    print(f'epoch {ep}: loss={running / n:.4f}  train={accuracy(X, Y):.4f}  '
          f'test={accuracy(Xt, Yt):.4f}  ({time.time() - t0:.0f}s)')

try:
    torch.save({k: v.detach() for k, v in
                dict(W1=W1, b1=b1, W2=W2, b2=b2, W3=W3, b3=b3, W4=W4, b4=b4).items()},
               'cnn_weights.pt')
    print('saved cnn_weights.pt')
except Exception as e:
    print('save skipped:', e)
