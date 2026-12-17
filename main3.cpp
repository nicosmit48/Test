#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>

int main() {

    const double pi = 3.141592653589793;

    // GE 6A6 Generator parameters
    const double frequency = 50.0;
    const double Isc = 28019.65642;   // Initial symmetrical RMS current (A)
    const double Ta = 0.215;           // Armature time constant (s)

    // Fault parameters
    const double faultTime = 0.015;    // Fault occurs at 15 ms
    const double duration = 1.0;       // Simulation duration (s)
    const double dt = 0.0001;          // Time step: 0.1 ms

    // Electrical parameters
    const double omega = 2.0 * pi * frequency;
    const double Ipeak = std::sqrt(2.0) * Isc;

    // Maximum DC offset condition:
    // Fault occurs at voltage zero crossing.
    // Current lags voltage by approximately 90 degrees.
    const double theta = std::atan(omega * Ta);

    // Fault inception voltage angle
    const double alpha = 0.0;

    std::ofstream file("waveform.csv");

    if (!file.is_open()) {
        std::cerr << "Error opening waveform.csv\n";
        return 1;
    }

    file << "Time_ms,AC_Current_A,DC_Offset_A,Total_Current_A\n";

    for (int n = 0; n <= static_cast<int>(duration / dt); ++n) {

        double t = n * dt;

        double Iac = 0.0;
        double Idc = 0.0;
        double Itotal = 0.0;

        if (t >= faultTime) {

            // Time elapsed since short circuit
            double tau = t - faultTime;

            // Symmetrical AC short-circuit current
            Iac = Ipeak *
                   std::sin(omega * tau + alpha - theta);

            // Exponentially decaying DC offset
            // Ensures current continuity at fault inception
            Idc = -Ipeak *
                   std::sin(alpha - theta) *
                   std::exp(-tau / Ta);

            // Total instantaneous fault current
            Itotal = Iac + Idc;
        }

        file << std::fixed << std::setprecision(6)
             << t * 1000.0 << ","
             << Iac << ","
             << Idc << ","
             << Itotal << "\n";
    }

    file.close();

    std::cout << "Generator short-circuit simulation completed.\n";
    std::cout << "Fault initiated at 15 ms.\n";
    std::cout << "Initial symmetrical RMS current: "
              << Isc << " A\n";
    std::cout << "Armature time constant: "
              << Ta << " s\n";
    std::cout << "Results saved to waveform.csv\n";

    return 0;
}
