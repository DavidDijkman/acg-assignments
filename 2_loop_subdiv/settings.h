#ifndef SETTINGS_H
#define SETTINGS_H

#include <QMatrix4x4>

#include "shadertypes.h"

/**
 * Enum that defines the two mesh selection modes.
 */
enum class SelectionMode { Vertex, Edge };

/**
 * Struct that contains all the settings of the program. Initialised with a
 * number of default values.
 */
typedef struct Settings {
  bool modelLoaded = false;
  bool wireframeMode = true;

  float FoV = 80;
  float dispRatio = 16.0f / 9.0f;
  float rotAngle = 0.0f;

  bool uniformUpdateRequired = true;
  bool showIsophotes = false;
  int isophoteFreq = 10;
  bool isophoteViewFixed = false;

  SelectionMode selectionMode = SelectionMode::Vertex;
  int selectedVertex = -1;
  int selectedEdge = -1;

  ShaderType currentShader = ShaderType::PHONG;

  QMatrix4x4 modelViewMatrix, projectionMatrix;
  QMatrix3x3 normalMatrix;
} Settings;

#endif  // SETTINGS_H
