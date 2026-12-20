# Pong AI

A Pong game built with C++ and SFML, featuring an AI-controlled paddle trained using a Decision Tree Classifier.

## Technologies

- C++
- SFML 3
- Python
- Scikit-learn
- Pandas
- Google Colab

## How the AI Works

1. Play the game and collect training data.
2. Upload the CSV dataset to Google Colab.
3. Train a Decision Tree using Scikit-learn.
4. Evaluate the model using test data.
5. Convert the learned decision tree into C++ rules.
6. Use those rules to control paddle 2.

## AI Inputs

The model uses six values to predict the paddle's next action.

- Ball X position
- Ball Y position
- Ball X velocity
- Ball Y velocity
- Paddle 2 Y position
- Predicted ball landing Y position

## AI Actions

- `UP`
- `DOWN`
- `STAY`

## Project Files

- `pingpong.cpp` — Game and AI logic
- `train_model.ipynb` — Model training notebook
- `training_data.csv` — Training dataset
- `court.png` — Game background
- `Roboto_Condensed-Bold.ttf` — Game font
- `ball-tap.wav` — Collision sound

## How to Run

1. Install a C++17 compiler and SFML 3.
2. Configure SFML Graphics, Window, System and Audio libraries.
3. Compile `pingpong.cpp`.
4. Keep the game assets in the program's working directory.
5. Run the game.

## How to Train the Model

1. Open `train_model.ipynb` in Google Colab.
2. Upload `training_data.csv`.
3. Run the notebook cells in order.
4. Review the accuracy and classification report.
5. Export the decision tree rules.
6. Replace the prediction function in `pingpong.cpp` with the new rules.

## Project Goal

The goal is to explore machine learning through a game and understand how a trained decision tree can control an AI opponent in real time.
.
HERE IS THE VIDEO LINK::https://youtu.be/0qQdsgxVYxs
