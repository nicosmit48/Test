#include <iostream>
#include <fstream>
#include <cmath>

int main()
{
    constexpr double PI = 3.141592653589793;
    constexpr double amplitude = 6350.0;
    constexpr double frequency = 50.0;

    std::ofstream file("waveform.csv");

    if (!file) {
        std::cerr << "Cannot create waveform.csv\n";
        return 1;
    }

    file << "time,phaseA,phaseB,phaseC\n";

    for (int i = 0; i <= 400; i++)
    {
        double t = i * 0.0001;
        double angle = 2.0 * PI * frequency * t;

        double a = amplitude * sin(angle);
        double b = amplitude * sin(angle - 2.0 * PI / 3.0);
        double c = amplitude * sin(angle + 2.0 * PI / 3.0);

        file << t << "," << a << ","
             << b << "," << c << "\n";
    }

    std::cout << "Waveform generated successfully\n";
    return 0;
}
