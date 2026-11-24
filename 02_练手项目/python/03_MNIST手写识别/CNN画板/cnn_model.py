"""CNN 前向（手搓版）——给画板用

权重来自训练脚本保存的 cnn_weights.pt（W1,b1,...,W4,b4）
"""
import os

import numpy as np
import torch
import torch.nn.functional as F

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_WEIGHTS = os.path.join(HERE, '..', 'cnn_weights.pt')


def conv2d(x, w, b=None, stride=1, padding=0):
    B, C, H, W = x.shape
    O, Cw, kH, kW = w.shape
    assert C == Cw, (C, Cw)
    if padding:
        x = F.pad(x, (padding,) * 4)
        H, W = H + 2 * padding, W + 2 * padding
    Ho = (H - kH) // stride + 1
    Wo = (W - kW) // stride + 1
    cols = x.unfold(2, kH, stride).unfold(3, kW, stride)
    cols = cols.permute(0, 2, 3, 1, 4, 5).reshape(B, Ho * Wo, C * kH * kW)
    out = cols @ w.reshape(O, -1).t()
    out = out.reshape(B, Ho, Wo, O).permute(0, 3, 1, 2)
    if b is not None:
        out = out + b.view(1, -1, 1, 1)
    return out


def maxpool2(x):
    B, C, H, W = x.shape
    x = x[:, :, :H // 2 * 2, :W // 2 * 2]
    x = x.reshape(B, C, H // 2, 2, W // 2, 2)
    return x.amax(dim=(3, 5))


def relu(x):
    return x.clamp_min(0)


def forward(x, P):
    h = relu(conv2d(x, P['W1'], P['b1']))
    h = maxpool2(h)
    h = relu(conv2d(h, P['W2'], P['b2']))
    h = maxpool2(h)
    h = h.reshape(h.shape[0], -1)
    h = relu(h @ P['W3'] + P['b3'])
    return h @ P['W4'] + P['b4']


def load_model(path=None):
    path = path or os.environ.get('CNN_WEIGHTS', DEFAULT_WEIGHTS)
    if not os.path.exists(path):
        raise FileNotFoundError(
            f'找不到权重 {path}\n先跑 mnist-cnn.py 训练，并把 cnn_weights.pt 放在同目录')
    return torch.load(path, map_location='cpu')


@torch.no_grad()
def predict(img28, P):
    """img28: (28,28) 的 [0,1] 像素，白字黑底；返回 10 类概率 (numpy)"""
    x = torch.from_numpy(np.asarray(img28, dtype='float32')).reshape(1, 1, 28, 28)
    logits = forward(x, P)
    p = torch.softmax(logits, dim=1)[0].numpy()
    return p
