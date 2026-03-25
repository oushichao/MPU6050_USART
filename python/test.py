import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
import random

# 1. 初始化数据列表 & 创建画布/子图
data = []
fig, ax = plt.subplots(figsize=(8, 4))  # 1个子图
line, = ax.plot(data)  # 画1条线（注意逗号，解包得到Line2D对象）

# 固定坐标轴范围，避免画面跳动
ax.set_ylim(0, 1)  # 随机数范围0~1，可根据需求修改

# 2. 回调函数：每100ms执行一次
def update(frame):
    # 追加1个随机数
    data.append(random.random())
    # 超过100个点时，删除最旧的（第0个元素）
    if len(data) > 100:
        data.pop(0)
    # 更新曲线数据：x为0~len(data)-1，y为当前data
    line.set_data(range(len(data)), data)
    # 控制x轴范围：未满100时扩展，满100后固定滚动
    ax.set_xlim(0, max(99, len(data)-1))
    return line,  # 必须返回可迭代对象（FuncAnimation要求）

# 3. 创建动画：每100ms调用一次update
ani = FuncAnimation(
    fig, 
    update, 
    interval=100,  # 100ms刷新一次
    blit=True      # 仅重绘变化部分，更流畅（可选）
)

# 显示动画
plt.show()