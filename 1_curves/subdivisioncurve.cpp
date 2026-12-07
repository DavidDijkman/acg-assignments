#include "subdivisioncurve.h"

#include <QDebug>
#include <QTextStream>

/**
 * @brief SubdivisionCurve::SubdivisionCurve Creates a new subdivision curve.
 */
SubdivisionCurve::SubdivisionCurve() {
  setMask("1 3 3 1");
}

/**
 * @brief SubdivisionCurve::presetNet Constructs a control net preset based on a
 * dropdown index.
 * @param preset Index of the preset.
 */
void SubdivisionCurve::presetNet(int preset) {
  netCoords.clear();

  switch (preset) {
    case 0:
      // Pentagon
      netCoords.reserve(5);
      netCoords.append(QVector2D(-0.25f, -0.5f));
      netCoords.append(QVector2D(-0.75f, 0.0f));
      netCoords.append(QVector2D(-0.25f, 0.75f));
      netCoords.append(QVector2D(0.75f, 0.5f));
      netCoords.append(QVector2D(0.5f, -0.75f));
      break;
    case 1:
      // Basis
      netCoords.reserve(9);
      netCoords.append(QVector2D(-1.0f, -0.25f));
      netCoords.append(QVector2D(-0.75f, -0.25f));
      netCoords.append(QVector2D(-0.5f, -0.25f));
      netCoords.append(QVector2D(-0.25f, -0.25f));
      netCoords.append(QVector2D(0.0f, 0.50f));
      netCoords.append(QVector2D(0.25f, -0.25f));
      netCoords.append(QVector2D(0.5f, -0.25f));
      netCoords.append(QVector2D(0.75f, -0.25f));
      netCoords.append(QVector2D(1.0f, -0.25f));
      break;
    case 2:
      // G
      netCoords.reserve(14);
      netCoords.append(QVector2D(0.75f, 0.35f));
      netCoords.append(QVector2D(0.75f, 0.75f));
      netCoords.append(QVector2D(-0.75f, 0.75f));
      netCoords.append(QVector2D(-0.75f, -0.75f));
      netCoords.append(QVector2D(0.75f, -0.75f));
      netCoords.append(QVector2D(0.75f, 0.0f));
      netCoords.append(QVector2D(0.0f, 0.0f));
      netCoords.append(QVector2D(0.0f, -0.2f));
      netCoords.append(QVector2D(0.55f, -0.2f));
      netCoords.append(QVector2D(0.55f, -0.55f));
      netCoords.append(QVector2D(-0.55f, -0.55f));
      netCoords.append(QVector2D(-0.55f, 0.55f));
      netCoords.append(QVector2D(0.55f, 0.55f));
      netCoords.append(QVector2D(0.55f, 0.35f));
      break;
  }
}

// TODO: create some sort of subdivide function

/**
 * @brief SubdivisionCurve::addPoint Adds a point to the control net.
 * @param p The point to add to the control net.
 */
void SubdivisionCurve::addPoint(QVector2D p) {
  netCoords.append(p);
  // you should probably recalculate the curve
}

/**
 * @brief SubdivisionCurve::setPointPosition Changes the position of a point in
 * the control net.
 * @param idx The index of the point to update the position of.
 * @param p The new position of the point.
 */
void SubdivisionCurve::setPointPosition(int idx, QVector2D p) {
  netCoords[idx] = p;
  // you should probably recalculate the curve
}

/**
 * @brief SubdivisionCurve::removePoint Removes a point from the control net.
 * @param idx The index of the point to remove.
 */
void SubdivisionCurve::removePoint(int idx) {
  netCoords.remove(idx);
  // you should probably recalculate the curve
}

/**
 * @brief SubdivisionCurve::setMask Set the first and second stencil masks based
 * on the provided string. Note that first/second stencil does not necessarily
 * correspond to odd/even stencil; it might be even/odd!
 * @param stringMask The string mask containing integers.
 */
void SubdivisionCurve::setMask(const QString& stringMask) {
  subdivMask.clear();

  QString trimmedMask = stringMask.trimmed();

  // Convert to sequence of integers
  QTextStream intSeq(&trimmedMask);
  while (!intSeq.atEnd()) {
    int k;
    intSeq >> k;
    subdivMask.append(k);
  }

  firstStencil.clear();
  secondStencil.clear();

  for (int k = 0; k < subdivMask.size(); ++k) {
    if (k % 2) {
      firstStencil.append(subdivMask[k]);
    } else {
      secondStencil.append(subdivMask[k]);
    }
  }

  // Note that first/second is not always odd/even; it might be even/odd
  qDebug() << ":: Extracted stencils" << firstStencil << "and" << secondStencil;
}

/**
 * @brief SubdivisionCurve::findClosest Finds the index of the closest point in
 * the control net to the provided point.
 * @param p The point to find the closest point to.
 * @param maxDist The maximum distance a point and the provided point can have.
 * Is a value between 0 and 1.
 * @return The index of the closest point to the provided point. Returns -1 if
 * no point was found within the maximum distance.
 */
int SubdivisionCurve::findClosest(const QVector2D& p, const float maxDist) {
  int ptIndex = -1;
  float currentDist, minDist = 4;

  for (int k = 0; k < netCoords.size(); k++) {
    currentDist = netCoords[k].distanceToPoint(p);
    if (currentDist < minDist) {
      minDist = currentDist;
      ptIndex = k;
    }
  }
  if (minDist >= maxDist) {
    return -1;
  }

  return ptIndex;
}

/**
 * @brief applies a single subdivision step by applying the subdivision mask.
 * @param P poits to subdivide
 */
QVector<QVector2D> SubdivisionCurve::subdivideOnce(const QVector<QVector2D>& P) {
  const int n = P.size();
  int sum = 0; 
  for (int w : subdivMask) sum += w;

  const float norm = 2.0f / sum;
  const int c = (subdivMask.size() - 1) / 2; // mask center
  const int u = 2 * n - 1;                   // length of the upsampled sequence
  const int first = subdivMask.size() - 1 - c;      // window starts at u[0]
  const int last  = u - 1 - c;               // window ends at u[u-1]

  QVector<QVector2D> out;
  for (int j = first; j <= last; ++j) {
    QVector2D acc(0, 0);
    for (int i = 0; i < subdivMask.size(); ++i) {
      int k = j + c - i;            // always in [0, u-1] here
      if (k % 2) continue;          // odd entries are zero
      acc += subdivMask[i] * norm * P[k / 2];
    }
    out.append(acc);
  }
  return out;                       // 2n - L points (empty if n is too small)
}

/**
 * @brief Recursively applies subdivision.
 * @param P poits to subdivide
 * @param levels how many times to subdivide
 */
QVector<QVector2D> SubdivisionCurve::subdivide(QVector<QVector2D> P, int levels) {
  while (levels-- > 0 && !P.isEmpty()) P = subdivideOnce(P);
  return P;
}

/**
 * @brief Computes the range of points affected by the selected control point.
 * @param idx the control point in question
 * @param levels level of subdivision
 */
QPair<int,int> SubdivisionCurve::influencedRange(int idx, int levels) const {
  const int L = subdivMask.size();
  int n = netCoords.size();
  int lo = idx, hi = idx;
  for (int l = 0; l < levels; ++l) {
    n = 2 * n - L;                       // size of this step's output
    lo = qMax(0, 2 * lo - L + 1);        // affected points
    hi = qMin(n - 1, 2 * hi);        
  }
  if (n <= 0 || lo > hi) return {0, -1};  // empty
  return {lo, hi};
}
