// Source exposure: mixed (the pinned image listing; names and declarations from the sibling decompilation through bshavok/Nurbs_cb7b90.h, labelled there; CrashLogger PDB names of the point functions).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.00.23506-o2-fpfast-noeh.json
// 0xcb48e0 Nurbs_cb7b90::DersBasisFuns
// Adapted bodies: none.
// Update 1: Havok code, its only direct caller (CurveDerivs, 0xcb7b90) sums points whose operator+= (0xcb1e90) CrashLogger names hkaNURBS::Point::operator+=; 19.00.23918 tried, same size but one loop set-up and the order of two index sums differ in all of 288 forms, and the functions of the class on both sides (0xcb44f0, 0xcb5190) come out with another size there
// Labels: Nurbs_cb7b90.h.
#include "Nurbs_cb7b90_cb48e0.h"

// Writes to ders the basis functions of degree p that are not zero at u, which lies in the knot span i, and their derivatives
// up to the order n.
void Nurbs_cb7b90::DersBasisFuns(int i, float u, int p, int n, const ArrayView_cb7b90<float>& U, float (*const ders)[4])
{
    float ndu[4][4];
    float a[2][4];
    float left[4];
    float right[4];
    ndu[0][0] = 1.0f;
    for (int j = 1; j <= p; ++j) {
        left[j] = u - U[i + 1 - j];
        right[j] = U[i + j] - u;
        float saved = 0.0f;
        for (int r = 0; r < j; ++r) {
            ndu[j][r] = right[r + 1] + left[j - r];
            const float temp = ndu[r][j - 1] / ndu[j][r];
            ndu[r][j] = saved + right[r + 1] * temp;
            saved = left[j - r] * temp;
        }
        ndu[j][j] = saved;
    }
    for (int j = 0; j <= p; ++j) {
        ders[0][j] = ndu[j][p];
    }
    for (int r = 0; r <= p; ++r) {
        int s1 = 0;
        int s2 = 1;
        a[0][0] = 1.0f;
        for (int k = 1; k <= n; ++k) {
            float d = 0.0f;
            const int rk = r - k;
            const int pk = p - k;
            if (r >= k) {
                a[s2][0] = a[s1][0] / ndu[pk + 1][rk];
                d = a[s2][0] * ndu[rk][pk];
            }
            const int j1 = rk >= -1 ? 1 : -rk;
            const int j2 = r - 1 <= pk ? k - 1 : p - r;
            for (int j = j1; j <= j2; ++j) {
                a[s2][j] = (a[s1][j] - a[s1][j - 1]) / ndu[pk + 1][rk + j];
                d += a[s2][j] * ndu[rk + j][pk];
            }
            if (r <= pk) {
                a[s2][k] = -a[s1][k - 1] / ndu[pk + 1][r];
                d += a[s2][k] * ndu[r][pk];
            }
            ders[k][r] = d;
            const int j = s1;
            s1 = s2;
            s2 = j;
        }
    }
    int r = p;
    for (int k = 1; k <= n; ++k) {
        for (int j = 0; j <= p; ++j) {
            ders[k][j] *= r;
        }
        r *= p - k;
    }
}
