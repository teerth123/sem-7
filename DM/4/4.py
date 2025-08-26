import matplotlib.pyplot as plt
import numpy as np

# Dataset: age and category
ages = [5, 8, 12, 15, 18, 22, 25, 30, 35, 45, 60, 70]
category = ["Kid","Kid","Teen","Teen","Teen",
            "Adult","Adult","Adult","Adult","Adult",
            "Senior","Senior"]

# Convert to numpy array for convenience
ages_array = np.array(ages)

# Five-number summary
minimum = np.min(ages_array)
q1 = np.percentile(ages_array, 25)
median = np.median(ages_array)
q3 = np.percentile(ages_array, 75)
maximum = np.max(ages_array)

# Output dataset
print("Dataset (Age - Category):")
for age, cat in zip(ages, category):
    print(f"{age} - {cat}")

# Output five-number summary
print("\nFive-Number Summary:")
print(f"Minimum: {minimum}")
print(f"Q1 (25th percentile): {q1}")
print(f"Median (50th percentile): {median}")
print(f"Q3 (75th percentile): {q3}")
print(f"Maximum: {maximum}")

# Boxplot
plt.figure(figsize=(8, 5))
plt.boxplot(ages_array, vert=True, patch_artist=True, notch=True)
plt.title("Boxplot of Ages")
plt.ylabel("Age")
plt.show()
