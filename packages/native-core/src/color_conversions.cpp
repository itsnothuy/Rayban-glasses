#include "color_conversions.h"
#include <cmath>
#include <algorithm>

namespace ColorAssist {

ColorRGB ColorConversions::sRGBToLinear(const ColorRGB& srgb) {
    auto toLinear = [](float channel) {
        if (channel <= 0.04045f) {
            return channel / 12.92f;
        } else {
            return std::pow((channel + 0.055f) / 1.055f, 2.4f);
        }
    };
    
    return ColorRGB(
        toLinear(srgb.r),
        toLinear(srgb.g),
        toLinear(srgb.b)
    );
}

ColorRGB ColorConversions::linearToSRGB(const ColorRGB& linear) {
    auto toSRGB = [](float channel) {
        if (channel <= 0.0031308f) {
            return 12.92f * channel;
        } else {
            return 1.055f * std::pow(channel, 1.0f / 2.4f) - 0.055f;
        }
    };
    
    return ColorRGB(
        toSRGB(linear.r),
        toSRGB(linear.g),
        toSRGB(linear.b)
    );
}

ColorXYZ ColorConversions::rgbToXYZ(const ColorRGB& rgb) {
    // sRGB to XYZ matrix (D65 illuminant)
    const float matrix[9] = {
        0.4124564f, 0.3575761f, 0.1804375f,
        0.2126729f, 0.7151522f, 0.0721750f,
        0.0193339f, 0.1191920f, 0.9503041f
    };
    
    return ColorXYZ(
        matrix[0] * rgb.r + matrix[1] * rgb.g + matrix[2] * rgb.b,
        matrix[3] * rgb.r + matrix[4] * rgb.g + matrix[5] * rgb.b,
        matrix[6] * rgb.r + matrix[7] * rgb.g + matrix[8] * rgb.b
    );
}

ColorRGB ColorConversions::xyzToRGB(const ColorXYZ& xyz) {
    // XYZ to sRGB matrix (D65 illuminant)
    const float matrix[9] = {
         3.2404542f, -1.5371385f, -0.4985314f,
        -0.9692660f,  1.8760108f,  0.0415560f,
         0.0556434f, -0.2040259f,  1.0572252f
    };
    
    return ColorRGB(
        matrix[0] * xyz.x + matrix[1] * xyz.y + matrix[2] * xyz.z,
        matrix[3] * xyz.x + matrix[4] * xyz.y + matrix[5] * xyz.z,
        matrix[6] * xyz.x + matrix[7] * xyz.y + matrix[8] * xyz.z
    );
}

float ColorConversions::f(float t) {
    if (t > epsilon) {
        return std::cbrt(t);
    } else {
        return (kappa * t + 16.0f) / 116.0f;
    }
}

float ColorConversions::f_inv(float t) {
    if (t > epsilon) {
        return t * t * t;
    } else {
        return (116.0f * t - 16.0f) / kappa;
    }
}

ColorLAB ColorConversions::xyzToLAB(const ColorXYZ& xyz) {
    float fx = f(xyz.x / Xn);
    float fy = f(xyz.y / Yn);
    float fz = f(xyz.z / Zn);
    
    return ColorLAB(
        116.0f * fy - 16.0f,
        500.0f * (fx - fy),
        200.0f * (fy - fz)
    );
}

ColorXYZ ColorConversions::labToXYZ(const ColorLAB& lab) {
    float fy = (lab.L + 16.0f) / 116.0f;
    float fx = lab.a / 500.0f + fy;
    float fz = fy - lab.b / 200.0f;
    
    return ColorXYZ(
        Xn * f_inv(fx),
        Yn * f_inv(fy),
        Zn * f_inv(fz)
    );
}

ColorLMS ColorConversions::rgbToLMS(const ColorRGB& rgb) {
    // Hunt-Pointer-Estevez transformation matrix
    const float matrix[9] = {
         0.4002f,  0.7076f, -0.0808f,
        -0.2263f,  1.1653f,  0.0457f,
         0.0000f,  0.0000f,  0.9182f
    };
    
    return ColorLMS(
        matrix[0] * rgb.r + matrix[1] * rgb.g + matrix[2] * rgb.b,
        matrix[3] * rgb.r + matrix[4] * rgb.g + matrix[5] * rgb.b,
        matrix[6] * rgb.r + matrix[7] * rgb.g + matrix[8] * rgb.b
    );
}

ColorRGB ColorConversions::lmsToRGB(const ColorLMS& lms) {
    // Inverse Hunt-Pointer-Estevez transformation matrix
    const float matrix[9] = {
         1.8502f, -1.1383f,  0.2384f,
         0.3668f,  0.6438f, -0.0107f,
         0.0000f,  0.0000f,  1.0888f
    };
    
    return ColorRGB(
        matrix[0] * lms.L + matrix[1] * lms.M + matrix[2] * lms.S,
        matrix[3] * lms.L + matrix[4] * lms.M + matrix[5] * lms.S,
        matrix[6] * lms.L + matrix[7] * lms.M + matrix[8] * lms.S
    );
}

ColorLAB ColorConversions::sRGBToLAB(const ColorRGB& srgb) {
    ColorRGB linear = sRGBToLinear(srgb);
    ColorXYZ xyz = rgbToXYZ(linear);
    return xyzToLAB(xyz);
}

ColorRGB ColorConversions::labToSRGB(const ColorLAB& lab) {
    ColorXYZ xyz = labToXYZ(lab);
    ColorRGB linear = xyzToRGB(xyz);
    ColorRGB srgb = linearToSRGB(linear);
    return clampRGB(srgb);
}

ColorRGB ColorConversions::clampRGB(const ColorRGB& rgb) {
    return ColorRGB(
        std::max(0.0f, std::min(1.0f, rgb.r)),
        std::max(0.0f, std::min(1.0f, rgb.g)),
        std::max(0.0f, std::min(1.0f, rgb.b))
    );
}

} // namespace ColorAssist
