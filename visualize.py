import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
comp_coords = pd.read_csv("./comp.csv")
phys_coords = pd.read_csv("./phys.csv")

plt.figure()
sns.scatterplot(data = phys_coords, x = "x", y = "y")
plt.show()