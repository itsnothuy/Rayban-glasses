#include "deltae2000.h"
#include <cmath>
#include <algorithm>

namespace ColorAssist {

float DeltaE2000::degrees(float radians) {
    return radians * 180.0f / pi;
}

float DeltaE2000::radians(float degrees) {
    return degrees * pi / 180.0f;
}

float DeltaE2000::hpf(float x, float y) {
    if (x == 0.0f && y == 0.0f) {
        return 0.0f;
    }
    float tmphp = degrees(std::atan2(x, y));
    if (tmphp >= 0.0f) {
        return tmphp;
    } else {
        return tmphp + 360.0f;
    }
}

float DeltaE2000::dhpf(float C1, float C2, float h1p, float h2p) {
    if (C1 * C2 == 0.0f) {
        return 0.0f;
    }
    
    float dhp = h2p - h1p;
    if (dhp > 180.0f) {
        dhp -= 360.0f;
    } else if (dhp < -180.0f) {
        dhp += 360.0f;
    }
    return dhp;
}

float DeltaE2000::ahpf(float C1, float C2, float h1p, float h2p) {
    if (C1 * C2 == 0.0f) {
        return h1p + h2p;
    }
    
    float sum = h1p + h2p;
    float diff = std::abs(h1p - h2p);
    
    if (diff <= 180.0f) {
        return sum / 2.0f;
    } else if (sum < 360.0f) {
        return (sum + 360.0f) / 2.0f;
    } else {
        return (sum - 360.0f) / 2.0f;
    }
}

float DeltaE2000::calculate(const ColorLAB& lab1, const ColorLAB& lab2) {
    return calculate(lab1, lab2, 1.0f, 1.0f, 1.0f);
}

float DeltaE2000::calculate(const ColorLAB& lab1, const ColorLAB& lab2,
                           float kL, float kC, float kH) {
    // Calculate C1, C2
    float C1 = std::sqrt(lab1.a * lab1.a + lab1.b * lab1.b);
    float C2 = std::sqrt(lab2.a * lab2.a + lab2.b * lab2.b);
    
    // Calculate Cab
    float Cab = (C1 + C2) / 2.0f;
    
    // Calculate G
    float Cab7 = std::pow(Cab, 7.0f);
    float G = 0.5f * (1.0f - std::sqrt(Cab7 / (Cab7 + std::pow(25.0f, 7.0f))));
    
    // Calculate a1p, a2p
    float a1p = lab1.a * (1.0f + G);
    float a2p = lab2.a * (1.0f + G);
    
    // Calculate C1p, C2p
    float C1p = std::sqrt(a1p * a1p + lab1.b * lab1.b);
    float C2p = std::sqrt(a2p * a2p + lab2.b * lab2.b);
    
    // Calculate Cbarp
    float Cbarp = (C1p + C2p) / 2.0f;
    
    // Calculate h1p, h2p
    float h1p = hpf(lab1.b, a1p);
    float h2p = hpf(lab2.b, a2p);
    
    // Calculate dhp
    float dhp = dhpf(C1p, C2p, h1p, h2p);
    
    // Calculate dLp, dCp, dHp
    float dLp = lab2.L - lab1.L;
    float dCp = C2p - C1p;
    float dHp = 2.0f * std::sqrt(C1p * C2p) * std::sin(radians(dhp) / 2.0f);
    
    // Calculate ahp
    float ahp = ahpf(C1p, C2p, h1p, h2p);
    
    // Calculate T
    float T = 1.0f
        - 0.17f * std::cos(radians(ahp - 30.0f))
        + 0.24f * std::cos(radians(2.0f * ahp))
        + 0.32f * std::cos(radians(3.0f * ahp + 6.0f))
        - 0.20f * std::cos(radians(4.0f * ahp - 63.0f));
    
    // Calculate Lbarp
    float Lbarp = (lab1.L + lab2.L) / 2.0f;
    
    // Calculate SL, SC, SH
    float Lbarp50 = Lbarp - 50.0f;
    float Lbarp50sq = Lbarp50 * Lbarp50;
    float SL = 1.0f + (0.015f * Lbarp50sq) / std::sqrt(20.0f + Lbarp50sq);
    float SC = 1.0f + 0.045f * Cbarp;
    float SH = 1.0f + 0.015f * Cbarp * T;
    
    // Calculate RT
    float dtheta = 30.0f * std::exp(-std::pow((ahp - 275.0f) / 25.0f, 2.0f));
    float Cbarp7 = std::pow(Cbarp, 7.0f);
    float RC = 2.0f * std::sqrt(Cbarp7 / (Cbarp7 + std::pow(25.0f, 7.0f)));
    float RT = -RC * std::sin(2.0f * radians(dtheta));
    
    // Calculate dE00
    float dLpKLSL = dLp / (kL * SL);
    float dCpKCSC = dCp / (kC * SC);
    float dHpKHSH = dHp / (kH * SH);
    
    float dE00 = std::sqrt(
        dLpKLSL * dLpKLSL +
        dCpKCSC * dCpKCSC +
        dHpKHSH * dHpKHSH +
        RT * dCpKCSC * dHpKHSH
    );
    
    return dE00;
}

} // namespace ColorAssist
