"""生成多元（多权重）线性回归练习数据。

真值： y = 3·x1 − 1.5·x2 + 0.5·x3 + 0·x4 + 2 + 噪声
       ⚠️ x4 是【无关特征】（真权重 = 0）—— 看模型能不能把它学成 ~0

⭐⭐ 故意设计：四个特征的【尺度差 100 倍】
       x1 ~ U(0,10)   →  E[x²] ≈ 33
       x2 ~ U(0,1)    →  E[x²] ≈ 0.33
       x3 ~ U(0,10)
       x4 ~ U(0,1)
   → 不标准化的话，梯度下降大概率跑不动。这是 feature，不是 bug。

产出：data/linreg_multi.csv（5 列：x1,x2,x3,x4,y）
"""
import os
import numpy as np

SEED = 20261015
N = 200
W_TRUE = np.array([3.0, -1.5, 0.5, 0.0])
B_TRUE = 2.0
SIGMA = 1.0

rng = np.random.default_rng(SEED)
x1 = rng.uniform(0.0, 10.0, N)
x2 = rng.uniform(0.0, 1.0, N)
x3 = rng.uniform(0.0, 10.0, N)
x4 = rng.uniform(0.0, 1.0, N)
X_raw = np.column_stack([x1, x2, x3, x4])
y = X_raw @ W_TRUE + B_TRUE + rng.normal(0.0, SIGMA, N)

here = os.path.dirname(os.path.abspath(__file__))
out_dir = os.path.join(here, "data")
os.makedirs(out_dir, exist_ok=True)
out = os.path.join(out_dir, "linreg_multi.csv")
np.savetxt(out, np.column_stack([X_raw, y]), delimiter=",", header="x1,x2,x3,x4,y",
           comments="", fmt="%.4f")

# ---- 解析解（对答案用）----
X = np.column_stack([X_raw, np.ones(N)])
theta_ols = np.linalg.lstsq(X, y, rcond=None)[0]
mse_ols = float(np.mean((X @ theta_ols - y) ** 2))

# ---- 条件数：决定 lr 上限 ----
H = X.T @ X / N
ev = np.linalg.eigvalsh(H)

# ---- 标准化之后的条件数（对比用）----
Xs = (X_raw - X_raw.mean(axis=0)) / X_raw.std(axis=0)
Xs = np.column_stack([Xs, np.ones(N)])
ev_s = np.linalg.eigvalsh(Xs.T @ Xs / N)

print("wrote        :", out)
print("rows         :", N, " cols: x1,x2,x3,x4,y")
print()
print("真值 w       :", W_TRUE, " b =", B_TRUE)
print("解析解 w     :", np.round(theta_ols[:4], 4), " b =", round(theta_ols[4], 4))
print("解析解 MSE   : %.4f" % mse_ols)
print()
print("各特征尺度   : x1∈%.1f..%.1f  x2∈%.2f..%.2f  x3∈%.1f..%.1f  x4∈%.2f..%.2f"
      % (x1.min(), x1.max(), x2.min(), x2.max(), x3.min(), x3.max(), x4.min(), x4.max()))
print()
print("X^T X / n 特征值 :", np.round(ev, 4))
print("  条件数 κ   : %.0f" % (ev.max() / ev.min()))
print("  lr 上限    : %.6f   ( = 2 / λmax )" % (2 / ev.max()))
print()
print("标准化之后   : 特征值", np.round(ev_s, 4), " κ = %.2f" % (ev_s.max() / ev_s.min()))
print("              lr 上限 = %.4f" % (2 / ev_s.max()))
