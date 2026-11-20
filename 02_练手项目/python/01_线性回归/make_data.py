"""生成线性回归练习数据（块 A ①）—— 固定种子，可复现。

真值：y = 3x + 2 + 噪声，  x ~ U(0, 10)，噪声 ~ N(0, 1)，n = 100
产出：data/linreg.csv（两列：x,y）
"""
import os
import numpy as np

SEED = 20261014
N = 100
W_TRUE, B_TRUE, SIGMA = 3.0, 2.0, 1.0

rng = np.random.default_rng(SEED)
x = rng.uniform(0.0, 10.0, N)
noise = rng.normal(0.0, SIGMA, N)
y = W_TRUE * x + B_TRUE + noise

here = os.path.dirname(os.path.abspath(__file__))
out_dir = os.path.join(here, "data")
os.makedirs(out_dir, exist_ok=True)
out = os.path.join(out_dir, "linreg.csv")
np.savetxt(out, np.column_stack([x, y]), delimiter=",", header="x,y", comments="", fmt="%.4f")

# ---- 只用于「对答案」的参考值（用解析解算出来的最优 w/b）----
X = np.column_stack([x, np.ones(N)])
w_ols, b_ols = np.linalg.lstsq(X, y, rcond=None)[0]
mse_ols = float(np.mean((X @ np.array([w_ols, b_ols]) - y) ** 2))

print("wrote      :", out)
print("rows       :", N)
print("x  range   : %.3f .. %.3f" % (x.min(), x.max()))
print("y  range   : %.3f .. %.3f" % (y.min(), y.max()))
print("true  w, b : %.4f  %.4f" % (W_TRUE, B_TRUE))
print("OLS   w, b : %.4f  %.4f" % (w_ols, b_ols))
print("OLS   MSE  : %.4f" % mse_ols)
