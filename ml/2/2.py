import pandas as pd
from sklearn.model_selection import train_test_split
from sklearn.tree import DecisionTreeClassifier
from sklearn.metrics import accuracy_score, classification_report
from sklearn.preprocessing import LabelEncoder

# 1. Load dataset
filename = "titanic.csv"
data = pd.read_csv(filename)

# 2. Handle missing values
data["Age"].fillna(data["Age"].mean(), inplace=True)   # replace missing ages with mean
data["Embarked"].fillna(data["Embarked"].mode()[0], inplace=True)  # fill with most common port

# 3. Encode categorical features
label_enc = LabelEncoder()
data["Sex"] = label_enc.fit_transform(data["Sex"])         # male=1, female=0
data["Embarked"] = label_enc.fit_transform(data["Embarked"])  # S,C,Q → 0,1,2

# 4. Select features (drop irrelevant ones like Name, Ticket, Cabin, PassengerId)
X = data.drop(["Survived", "Name", "Ticket", "Cabin", "PassengerId"], axis=1)
y = data["Survived"]

# 5. Train-test split
X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.2, random_state=42
)

# 6. Decision Tree model
clf = DecisionTreeClassifier(random_state=42, max_depth=5)  # limit depth to prevent overfitting
clf.fit(X_train, y_train)

# 7. Predictions
y_pred = clf.predict(X_test)

# 8. Evaluation
accuracy = accuracy_score(y_test, y_pred)
print("✅ Decision Tree Classification Results on Titanic Dataset:")
print(f"Accuracy: {accuracy:.2f}")
print("\nClassification Report:\n", classification_report(y_test, y_pred))

