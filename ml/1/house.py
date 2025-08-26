import pandas as pd
from sklearn.model_selection import train_test_split
from sklearn.tree import DecisionTreeRegressor
from sklearn.metrics import mean_squared_error, r2_score
import numpy as np

# 1. Load dataset
filename = "HousingData.csv"
data = pd.read_csv(filename)

# 2. Handle missing values (replace NA with column mean)
data.fillna(data.mean(numeric_only=True), inplace=True)

# 3. Split features (X) and target (y)
X = data.drop("MEDV", axis=1)
y = data["MEDV"]

# 4. Train-test split
X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.2, random_state=42
)

# 5. Decision Tree model
model = DecisionTreeRegressor(random_state=42, max_depth=5)  # you can tune max_depth
model.fit(X_train, y_train)

# 6. Predictions
y_pred = model.predict(X_test)

# 7. Evaluation
mse = mean_squared_error(y_test, y_pred)
rmse = np.sqrt(mse)
r2 = r2_score(y_test, y_pred)

print("✅ Decision Tree Regression Results:")
print(f"Mean Squared Error (MSE): {mse:.2f}")
print(f"Root Mean Squared Error (RMSE): {rmse:.2f}")
print(f"R² Score: {r2:.2f}")

