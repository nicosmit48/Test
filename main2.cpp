#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>

int main() {

    const double pi = 3.141592653589793;

    // Generator parameters
    const double frequency = 50.0;
    const double Isc = 28019.65642;   // RMS short-circuit current (A)
    const double Ta = 0.215;           // DC decay time constant (s)

    // Simulation parameters
    const double startDC = 0.015;      // DC offset starts at 15 ms
    const double duration = 1.0;       // Total simulation duration (s)
    const double dt = 0.0001;          // 0.1 ms time step

    const double omega = 2.0 * pi * frequency;
    const double Ipeak = std::sqrt(2.0) * Isc;

    std::ofstream file("waveform.csv");

    file << "Time_ms,AC_Current_A,DC_Offset_A,Total_Current_A\n";

    for (double t = 0.0; t <= duration; t += dt) {

        // Symmetrical AC short-circuit current
        double Iac = Ipeak * std::sin(omega * t);

        // DC offset introduced at 15 ms
        double Idc = 0.0;

        if (t >= startDC) {
            double elapsed = t - startDC;

            Idc = Ipeak * std::exp(-elapsed / Ta);
        }

        // Total instantaneous short-circuit current
        double Itotal = Iac + Idc;

        file << std::fixed << std::setprecision(6)
             << t * 1000.0 << ","
             << Iac << ","
             << Idc << ","
             << Itotal << "\n";
    }

    file.close();

    std::cout << "Simulation completed.\n";
    std::cout << "Results saved to waveforma.csv\n";

    return 0;
}
