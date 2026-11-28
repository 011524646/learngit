"""手写数字识别 —— 用鼠标在画板上写，实时预测

先跑一遍 mnist.py 生成 model.npz，再运行本文件：
    py gui.py
"""
import os

import numpy as np
import tkinter as tk
from PIL import Image, ImageDraw, ImageTk

CANVAS = 280          # 画板尺寸（像素），10 倍于 28，画起来不至于太粗
PEN = 22              # 笔宽（画板上的像素，缩小到 28 后会除以约 10）
TARGET = 20           # 裁剪后缩放到多少像素（MNIST 的数字约占 20x20）
HERE = os.path.dirname(os.path.abspath(__file__))


# ---------------- 模型 ----------------
def load_model(path=None):
    path = path or os.environ.get('MNIST_WEIGHTS', os.path.join(HERE, 'model.npz'))
    npz = np.load(path)
    return npz['W1'], npz['b1'], npz['W2'], npz['b2']


def predict(x, params):
    """x: (1,784) 的 [0,1] 像素；返回 10 类概率"""
    W1, b1, W2, b2 = params
    z1 = x @ W1 + b1
    a1 = np.maximum(z1, 0)
    z2 = a1 @ W2 + b2
    z2 = z2 - z2.max(axis=1, keepdims=True)
    e = np.exp(z2)
    return e / e.sum(axis=1, keepdims=True)


# ---------------- 预处理（最关键的一步）----------------
def preprocess(img):
    """把画板图对齐成 MNIST 的样子：裁到包围盒 -> 缩放到 20x20 -> 贴到 28x28 中心

    MNIST 的约定：白字黑底、数字约 20x20、四周各留 4 像素。
    不做这几步，模型基本认不出（因为它只见过这种排版的图）。
    """
    arr = np.array(img)
    ys, xs = np.nonzero(arr > 20)
    if len(xs) == 0:
        return None

    box = img.crop((xs.min(), ys.min(), xs.max() + 1, ys.max() + 1))
    w, h = box.size
    scale = TARGET / max(w, h)
    box = box.resize((max(1, round(w * scale)), max(1, round(h * scale))), Image.LANCZOS)

    canvas = Image.new('L', (28, 28), 0)
    canvas.paste(box, ((28 - box.width) // 2, (28 - box.height) // 2))
    return (np.array(canvas).astype('float32') / 255.0).reshape(1, 784)


# ---------------- 界面 ----------------
class App:
    def __init__(self, root, params):
        self.params = params
        self.img = Image.new('L', (CANVAS, CANVAS), 0)
        self.drawer = ImageDraw.Draw(self.img)
        self.last = None

        root.title('MNIST 手写识别')
        self.canvas = tk.Canvas(root, width=CANVAS, height=CANVAS, bg='black',
                                highlightthickness=0, cursor='crosshair')
        self.canvas.pack(padx=10, pady=10)
        self.canvas.bind('<Button-1>', self.on_press)
        self.canvas.bind('<B1-Motion>', self.on_drag)
        self.canvas.bind('<ButtonRelease-1>', self.on_release)

        bar = tk.Frame(root)
        bar.pack(fill='x', padx=10)
        tk.Button(bar, text='清空', command=self.clear).pack(side='left')
        self.result = tk.Label(bar, text='写一个数字', font=('Microsoft YaHei', 16))
        self.result.pack(side='left', padx=12)

        self.preview = tk.Label(root, text='', font=('Consolas', 10), fg='#666')
        self.preview.pack(pady=(0, 8))

        # 调试用：显示预处理之后的 28x28（放大 4 倍），看清模型到底看到了什么
        self.thumb = tk.Label(root, text='预处理结果（28×28 → 放大显示）',
                              font=('Microsoft YaHei', 9), fg='#888')
        self.thumb.pack()
        self.thumb_img = tk.Label(root)
        self.thumb_img.pack(pady=(0, 10))
        self.photo = None

    def on_press(self, e):
        self.last = (e.x, e.y)
        self.draw((e.x, e.y), (e.x, e.y))

    def on_drag(self, e):
        if self.last:
            self.draw(self.last, (e.x, e.y))
            self.last = (e.x, e.y)

    def on_release(self, e):
        self.last = None
        self.infer()

    def draw(self, p0, p1):
        self.drawer.line([p0, p1], fill=255, width=PEN, joint='curve')
        self.canvas.create_line(*p0, *p1, fill='white', width=PEN,
                                capstyle='round', smooth=True)

    def clear(self):
        self.img = Image.new('L', (CANVAS, CANVAS), 0)
        self.drawer = ImageDraw.Draw(self.img)
        self.canvas.delete('all')
        self.result.config(text='写一个数字')
        self.preview.config(text='')
        self.photo = None
        self.thumb_img.config(image='')

    def infer(self):
        x = preprocess(self.img)
        if x is None:
            return
        self.show_thumb(x)
        p = predict(x, self.params)[0]
        top = np.argsort(p)[::-1][:3]
        self.result.config(text=f'识别：{top[0]}　（{p[top[0]] * 100:.1f}%）')
        self.preview.config(text='  '.join(f'{k}:{p[k] * 100:.1f}%' for k in top))

    def show_thumb(self, x):
        small = (x.reshape(28, 28) * 255).astype('uint8')
        img = Image.fromarray(small).resize((112, 112), Image.NEAREST)
        self.photo = ImageTk.PhotoImage(img)
        self.thumb_img.config(image=self.photo)


def main():
    params = load_model()
    root = tk.Tk()
    App(root, params)
    root.mainloop()


if __name__ == '__main__':
    main()
