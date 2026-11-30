#pragma once
void setupCamera();
void applyCamera(int width, int height);
void cameraKeyboard(unsigned char key, int x, int y);
void cameraSpecialKeys(int key, int x, int y);
void cameraMouse(int button, int state, int x, int y);
void cameraMotion(int x, int y);
void resetCamera();

