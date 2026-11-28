from pathlib import Path

import torch
from torch import nn
from torch.utils.data import DataLoader
from torchvision import datasets, transforms

DATA = str(Path(__file__).resolve().parent / "data")

tf = transforms.Compose([
    transforms.ToTensor(),
    transforms.Normalize((0.4914, 0.4822, 0.4465),
                         (0.2470, 0.2435, 0.2616)),
])



test_ds = datasets.CIFAR10(root=DATA, train=False, download=False, transform=tf)
test_dl = DataLoader(test_ds, batch_size=256)




class Net(nn.Module):
    def __init__(self):
        super().__init__()
        self.conv1 = nn.Conv2d(3, 32, 3, padding=1)
        self.conv2 = nn.Conv2d(32, 64, 3, padding=1)
        self.pool = nn.MaxPool2d(2)
        self.fc = nn.Linear(64 * 8 * 8, 10)

    def forward(self, x):
        x = self.pool(torch.relu(self.conv1(x)))   # [B, 32, 16, 16]
        x = self.pool(torch.relu(self.conv2(x)))   # [B, 64,  8,  8]
        x = x.flatten(1)                           # [B, 4096]
        return self.fc(x)                          # [B, 10]





device = "cuda" if torch.cuda.is_available() else "cpu"
net = Net().to(device)



ckpt = Path(__file__).resolve().parent / "cifar_net.pt"
net.load_state_dict(torch.load(str(ckpt), map_location=device))
net.eval()





# 混淆矩阵：行=真实，列=预测
# 注意不要写 cm[yb, pred] += 1 —— 索引有重复时 PyTorch 只加一次
cm = torch.zeros(10, 10, dtype=torch.long)
with torch.no_grad():
    for xb, yb in test_dl:
        pred = net(xb.to(device)).argmax(1).cpu()
        idx = (yb * 10 + pred).long()
        cm += torch.bincount(idx, minlength=100).reshape(10, 10)





tot = cm.sum().item()
cor = cm.diagonal().sum().item()
print(f"test acc {cor/tot:.4f}  ({cor}/{tot})")

CLASSES = ["airplane", "automobile", "bird", "cat", "deer",
           "dog", "frog", "horse", "ship", "truck"]

per = cm.diagonal() / cm.sum(1).clamp_min(1)
for i, c in enumerate(CLASSES):
    print(f"{c:12s} {per[i]:.3f}")


# ---------- 画混淆矩阵 ----------
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

mat = cm.numpy()
fig, ax = plt.subplots(figsize=(8, 7), dpi=150)
im = ax.imshow(mat, cmap="Blues")
ax.set_xticks(range(10))
ax.set_xticklabels(CLASSES, rotation=45, ha="right")
ax.set_yticks(range(10))
ax.set_yticklabels(CLASSES)
ax.set_xlabel("predicted")
ax.set_ylabel("true")
ax.set_title(f"CIFAR-10 confusion matrix   acc={cor/tot:.3f}")

thr = mat.max() / 2
for i in range(10):
    for j in range(10):
        ax.text(j, i, mat[i, j], ha="center", va="center", fontsize=7,
                color="white" if mat[i, j] > thr else "#333")

fig.colorbar(im, ax=ax)
fig.tight_layout()
out = Path(__file__).resolve().parent / "confusion_matrix.png"
try:
    fig.savefig(out)
except PermissionError:
    out = Path(r"D:\project\dsh\tmp\confusion_matrix.png")
    out.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(out)
print("saved:", out)
