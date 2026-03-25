import matplotlib.pyplot as plt
import numpy as np
from matplotlib.animation import FuncAnimation
#六行一列，figsize=宽度×高度nrows=2,ncols=1,figsize=(8,8),constrained_layout=True
fig, ax = plt.subplots()
x=list(range(100))
# 生成100个【-800到800】的随机整数，转列表
ax_data = np.random.randint(-800, 800, size=100).tolist()
# 生成100个【0到1000】的随机浮点数，转列表
ay_data = np.random.uniform(0, 1000, size=100).tolist()
ax.plot(x,ax_data,label="AX")
ax.plot(x,ay_data,label="AY")
plt.legend()#显示图例
plt.show()#显示图窗                      
