#include <iostream>
using namespace std;

int main() {
    int choice;

    cout << "==== DTMF Tone Detector ====" << endl;
    cout << "1. Detect from file" << endl;
    cout << "2. Exit" << endl;
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {
        string filename;
        cout << "Enter audio file name: ";
        cin >> filename;

        // Call your DTMF detection function here
        cout << "Processing..." << endl;
    }
    else {
        cout << "Exiting program." << endl;
    }

    return 0;
}
#include "dtmf.h"
#include <cmath>
#include <vector>

using namespace std;

double goertzel(const vector<double>& samples, int sampleRate, double targetFreq) {
    int N = samples.size();
    double k = 0.5 + ((N * targetFreq) / sampleRate);
    double omega = (2.0 * M_PI * k) / N;
    double coeff = 2.0 * cos(omega);

    double q0 = 0, q1 = 0, q2 = 0;

    for (int i = 0; i < N; i++) {
        q0 = coeff * q1 - q2 + samples[i];
        q2 = q1;
        q1 = q0;
    }

    return sqrt(q1*q1 + q2*q2 - q1*q2*coeff);
}

char detectDTMF(const vector<double>& samples, int sampleRate) {

    vector<double> lowFreq = {697, 770, 852, 941};
    vector<double> highFreq = {1209, 1336, 1477, 1633};

    int lowIndex = 0, highIndex = 0;
    double maxLow = 0, maxHigh = 0;

    // Detect low frequency
    for (int i = 0; i < 4; i++) {
        double magnitude = goertzel(samples, sampleRate, lowFreq[i]);
        if (magnitude > maxLow) {
            maxLow = magnitude;
            lowIndex = i;
        }
    }

    // Detect high frequency
    for (int i = 0; i < 4; i++) {
        double magnitude = goertzel(samples, sampleRate, highFreq[i]);
        if (magnitude > maxHigh) {
            maxHigh = magnitude;
            highIndex = i;
        }
    }

    char keypad[4][4] = {
        {'1','2','3','A'},
        {'4','5','6','B'},
        {'7','8','9','C'},
        {'*','0','#','D'}
    };

    return keypad[lowIndex][highIndex];
}
#include <iostream>
#include <vector>
#include <cmath>
#include <map>

using namespace std;

const double PI = 3.14159265359;
const int SAMPLE_RATE = 8000;
const int N = 800;   // number of samples

// Generate a DTMF tone
vector<double> generateDTMF(double f1, double f2) {
    vector<double> signal(N);
    for (int i = 0; i < N; i++) {
        double t = (double)i / SAMPLE_RATE;
        signal[i] = sin(2 * PI * f1 * t) + sin(2 * PI * f2 * t);
    }
    return signal;
}

// Measure magnitude of a frequency
double detectFrequency(const vector<double>& signal, double freq) {
    double real = 0, imag = 0;
    for (int i = 0; i < N; i++) {
        double angle = 2 * PI * freq * i / SAMPLE_RATE;
        real += signal[i] * cos(angle);
        imag -= signal[i] * sin(angle);
    }
    return sqrt(real * real + imag * imag);
}

int main() {
    // Known DTMF frequencies
    vector<double> lowFreqs = {697, 770, 852, 941};
    vector<double> highFreqs = {1209, 1336, 1477};

    map<pair<int,int>, char> dtmfMap = {
        {{697,1209}, '1'}, {{697,1336}, '2'}, {{697,1477}, '3'},
        {{770,1209}, '4'}, {{770,1336}, '5'}, {{770,1477}, '6'},
        {{852,1209}, '7'}, {{852,1336}, '8'}, {{852,1477}, '9'},
        {{941,1336}, '0'}
    };

    // Generate signal for key '5' (770 + 1336)
    vector<double> signal = generateDTMF(770, 1336);

    double bestLow = 0, bestHigh = 0;
    double maxLowMag = 0, maxHighMag = 0;

    // Detect low frequency
    for (double f : lowFreqs) {
        double mag = detectFrequency(signal, f);
        if (mag > maxLowMag) {
            maxLowMag = mag;
            bestLow = f;
        }
    }

    // Detect high frequency
    for (double f : highFreqs) {
        double mag = detectFrequency(signal, f);
        if (mag > maxHighMag) {
            maxHighMag = mag;
            bestHigh = f;
        }
    }

    cout << "Detected Frequencies: "
         << bestLow << " Hz and " << bestHigh << " Hz\n";

    cout << "Detected Key: "
         << dtmfMap[{(int)bestLow, (int)bestHigh}] << endl;

    return 0;
}