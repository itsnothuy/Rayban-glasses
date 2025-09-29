#include "cvd_simulation.h"
#include "color_conversions.h"
#include <cmath>

namespace ColorAssist {

// Brettel matrices for dichromat simulation
const CVDSimulation::BrettelMatrices& CVDSimulation::getBrettelMatrices() {
    static const BrettelMatrices matrices = {
        // RGB to LMS (Hunt-Pointer-Estevez)
        {0.4002f, 0.7076f, -0.0808f,
         -0.2263f, 1.1653f, 0.0457f,
         0.0000f, 0.0000f, 0.9182f},
        
        // Protan (missing L cones)
        {0.0f, 2.02344f, -2.52581f,
         0.0f, 1.0f, 0.0f,
         0.0f, 0.0f, 1.0f},
        
        // Deutan (missing M cones)  
        {1.0f, 0.0f, 0.0f,
         0.494207f, 0.0f, 1.24827f,
         0.0f, 0.0f, 1.0f},
        
        // Tritan plane 1 (missing S cones, for RGB where B > G)
        {1.0f, 0.0f, 0.0f,
         0.0f, 1.0f, 0.0f,
         -0.395913f, 0.801109f, 0.0f},
        
        // Tritan plane 2 (missing S cones, for RGB where B <= G)
        {1.0f, 0.0f, 0.0f,
         0.0f, 1.0f, 0.0f,
         -0.012245f, 0.07121f, 0.0f}
    };
    return matrices;
}

ColorLMS CVDSimulation::applyMatrix(const ColorLMS& color, const std::array<float, 9>& matrix) {
    return ColorLMS(
        matrix[0] * color.L + matrix[1] * color.M + matrix[2] * color.S,
        matrix[3] * color.L + matrix[4] * color.M + matrix[5] * color.S,
        matrix[6] * color.L + matrix[7] * color.M + matrix[8] * color.S
    );
}

ColorRGB CVDSimulation::applyMatrix(const ColorRGB& color, const std::array<float, 9>& matrix) {
    return ColorRGB(
        matrix[0] * color.r + matrix[1] * color.g + matrix[2] * color.b,
        matrix[3] * color.r + matrix[4] * color.g + matrix[5] * color.b,
        matrix[6] * color.r + matrix[7] * color.g + matrix[8] * color.b
    );
}

ColorRGB CVDSimulation::simulateBrettel(const ColorRGB& color, CVDType type) {
    // Convert to LMS
    ColorLMS lms = ColorConversions::rgbToLMS(color);
    const auto& matrices = getBrettelMatrices();
    
    // Apply appropriate transformation based on CVD type
    ColorLMS simulated;
    switch (type) {
        case CVDType::Protanopia:
            simulated = applyMatrix(lms, matrices.lms2rgb_protan);
            break;
            
        case CVDType::Deuteranopia:
            simulated = applyMatrix(lms, matrices.lms2rgb_deutan);
            break;
            
        case CVDType::Tritanopia:
            // Use different matrix depending on where color lies
            if (color.b > color.g) {
                simulated = applyMatrix(lms, matrices.lms2rgb_tritan_1);
            } else {
                simulated = applyMatrix(lms, matrices.lms2rgb_tritan_2);
            }
            break;
            
        default:
            simulated = lms;
            break;
    }
    
    // Convert back to RGB
    return ColorConversions::lmsToRGB(simulated);
}

std::array<float, 9> CVDSimulation::getMachadoMatrix(CVDType type, float severity) {
    // Simplified Machado matrices for anomalous trichromacy
    // These are interpolated between normal vision (severity=0) and dichromat (severity=1)
    
    std::array<float, 9> matrix = {
        1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f
    };
    
    // Clamp severity
    severity = std::max(0.0f, std::min(1.0f, severity));
    
    switch (type) {
        case CVDType::Protanomaly:
            // Shift red perception towards green
            matrix[0] = 1.0f - 0.46f * severity;
            matrix[1] = 0.39f * severity;
            matrix[2] = 0.07f * severity;
            matrix[3] = 0.0f;
            matrix[4] = 1.0f;
            matrix[5] = 0.0f;
            break;
            
        case CVDType::Deuteranomaly:
            // Shift green perception
            matrix[0] = 0.0f;
            matrix[1] = 1.0f;
            matrix[2] = 0.0f;
            matrix[3] = 0.43f * severity;
            matrix[4] = 1.0f - 0.48f * severity;
            matrix[5] = 0.05f * severity;
            break;
            
        case CVDType::Tritanomaly:
            // Shift blue perception
            matrix[6] = 0.03f * severity;
            matrix[7] = 0.11f * severity;
            matrix[8] = 1.0f - 0.14f * severity;
            break;
            
        default:
            break;
    }
    
    return matrix;
}

ColorRGB CVDSimulation::simulateMachado(const ColorRGB& color, CVDType type, float severity) {
    // Get transformation matrix for the given type and severity
    auto matrix = getMachadoMatrix(type, severity);
    
    // Apply matrix transformation
    return applyMatrix(color, matrix);
}

ColorRGB CVDSimulation::simulate(const ColorRGB& color, const CVDProfile& profile) {
    // No simulation for normal vision
    if (profile.type == CVDType::None) {
        return color;
    }
    
    // Dichromat types use Brettel
    if (profile.type == CVDType::Protanopia ||
        profile.type == CVDType::Deuteranopia ||
        profile.type == CVDType::Tritanopia) {
        return simulateBrettel(color, profile.type);
    }
    
    // Anomalous trichromacy uses Machado
    return simulateMachado(color, profile.type, profile.severity);
}

void CVDSimulation::simulateFrame(ColorRGB* frame, size_t width, size_t height,
                                 const CVDProfile& profile) {
    // Process each pixel
    size_t pixelCount = width * height;
    for (size_t i = 0; i < pixelCount; ++i) {
        frame[i] = simulate(frame[i], profile);
    }
}

} // namespace ColorAssist
