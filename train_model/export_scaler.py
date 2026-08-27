import joblib
import numpy as np

scaler = joblib.load("scaler.pkl")

means = scaler.mean_
scales = scaler.scale_

print("MEANS:")
print(means)

print("\nSCALES:")
print(scales)

with open("scaler.h", "w") as f:
    f.write("#pragma once\n\n")
    f.write("static const float SCALER_MEAN[16] = {\n")
    f.write(", ".join(map(str, means)))
    f.write("\n};\n\n")

    f.write("static const float SCALER_SCALE[16] = {\n")
    f.write(", ".join(map(str, scales)))
    f.write("\n};\n")