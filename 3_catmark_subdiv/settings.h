#ifndef SETTINGS_H
#define SETTINGS_H

#include <QMatrix4x4>

#include "shadertypes.h"

/**
 * Enum that defines the way the patches should be rendered
 */
enum class PatchType { Planar, CubicBSpline, Bezier };   // same order as the combo box items

/**
 * Struct that contains all the settings of the program. Initialised with a
 * number of default values.
 */
typedef struct Settings {
  bool modelLoaded = false;
  bool wireframeMode = true;
  bool tesselationMode = false;
  bool showCpuMesh = true;

  float FoV = 80;
  float dispRatio = 16.0f / 9.0f;
  float rotAngle = 0.0f;

  // for the projecting to the subdiv limit
  bool limitPositions = false;
  // for selecting the type of tesselation
  PatchType patchType = PatchType::Planar;

  bool uniformUpdateRequired = true;

  ShaderType currentShader = ShaderType::PHONG;

  QMatrix4x4 modelViewMatrix, projectionMatrix;
  QMatrix3x3 normalMatrix;
} Settings;

#endif  // SETTINGS_H
