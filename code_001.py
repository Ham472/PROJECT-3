from tensorflow import keras
import cv2
import numpy as np
import os

# Step 1: Load the pre-trained model
model = keras.models.load_model("tomato-disease-detection-model.h5", compile=False)
print("Model loaded successfully!")

#print("\nModel summary:")
#model.summary()

#print("\nNumber of layers:", len(model.layers))

#print("\nOutput layer:")
#print(model.layers[-1])

# Check model details
#print("input shape:", model.input_shape)
print("output shape:", model.output_shape)

# Step 2: Define disease classes
classes = ["Bacterial-spot", "Early Blight", "Healthy", "Late Blight", "Leaf-mold", "Mosaic-virus", "Septoria-leaf-spot", "Yellow-leaf-curl-virus"]

# Disease recommendations
solutions = {
    "Healthy":
             """plant is healthy.
Recommendations:
- Continue normal watering
- Monitor plant regularly
- Maintain proper nutrition
- No treatement required.
""",
             "Leaf-mold":
             """Leaf-mold detected.
Recommendations:
- Remove infected leaves.
- Improve air circulation around plants.
- Reduce humidity lavels.
- Avoid overhead irrigation.
- Apply a recommended fungicide if infection spreads.
"""}

# Step 3: Load and preprocess image
image_path = r"C:\Users\lenovo\OneDrive\Desktop\Projecct 3\Correct_MDL_analysis\Healthy_014.png"

#print("Checking:", image_path)
#print("File exists:", os.path.exists(image_path))
img = cv2.imread(image_path)
img = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)
print("Loaded image:", image_path)
print("Image shape:", img.shape)
print("Image path:", image_path)
#print("Image loaded:", img is not None)

cv2.imshow("Test Image", img)
cv2.waitKey(0)
cv2.destroyAllWindows()

if img is None:
    print("Error: Image not found!")
    exit()

# Resize image to model input size
img = cv2.resize(img, (256, 256))


# Normalize pixel values
img = img.astype("float32") 

# Add batch dimension
img = np.expand_dims(img, axis=0)

# Step 4: Run prediction
prediction = model.predict(img)

# Step 5: Get result
predicted_index = np.argmax(prediction)

predicted_class = classes[predicted_index]

confidence = np.max(prediction) * 100

# Confidence threshold
if predicted_class not in ["Healthy", "Leaf-mold"]:
    predicted_class = "Unknown"

# Disease recommendations
recommendations = {
    "Healthy":
             """plant is healthy.
Recommendations:
- Continue normal watering
- Monitor plant regularly
- Maintain proper nutrition
- No treatement required.
""",
             "Leaf-mold":
             """Leaf-mold detected.
Recommendations:
- Remove infected leaves.
- Improve air circulation around plants.
- Reduce humidity lavels.
- Avoid overhead irrigation.
- Apply a recommended fungi
""",
    "Unknown":
    """The model is not confident enough to identify the disease.
Recommendations:
- Capture a clearer image.
- Ensure good lighting
- Bring the camera closer to the leaf.
- Consult an agricultural expert if symptoms persist
"""}

#print("\nClass probabilities:")
for i, disease in enumerate(classes):
    print(f"{disease}: {prediction[0][i]*100:.6f}%")

# Step 6: Display results
#print("\nPrediction probabilities:")
#print(prediction)

print("\n=====================================")
print(" TOMATO DISEASE ANALYSIS")
print("\n=====================================")

print("\nDetected Disease:")
print(predicted_class)

print(f"\nConfidence: {confidence: .4f}%")

# Display recommendations
print("\nSuggested Solution:")
if predicted_class in recommendations:
    print(recommendations[predicted_class])
else:
    print("\nNo recommendation available.")



