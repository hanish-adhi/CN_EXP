
#include <iostream>
#include <string>
using namespace std;

// Modulo-2 (XOR) division
void crcDivision(string &data, const string &generator) {

    int genLen = generator.length();

    for (int i = 0; i + genLen <= (int)data.length(); i++) {

        if (data[i] == '1') {

            for (int j = 0; j < genLen; j++) {

                data[i + j] =
                    (data[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }
}

int main() {

    string generator, message, received;

    cout << "Enter the generation polynomial:\n";
    cin >> generator;

    cout << "Enter the message:\n";
    cin >> message;

    // Validate generator and message
    if (generator.length() < 2 ||
        generator.find_first_not_of("01") != string::npos ||
        message.find_first_not_of("01") != string::npos ||
        generator[0] != '1') {

        cout << "Invalid binary input\n";
        return 1;
    }

    int r = generator.length() - 1;

    // Sender: append r zeros
    string temp = message + string(r, '0');

    cout << "\nMessage polynomial appended with zeros:\n";
    cout << temp << "\n";

    // Perform modulo-2 division
    crcDivision(temp, generator);

    // Extract checksum
    string checksum = temp.substr(temp.length() - r);

    cout << "Checksum (remainder):\n";
    cout << checksum << "\n";

    // Create final codeword
    string codeword = message + checksum;

    cout << "\nMessage with checksum appended:\n";
    cout << codeword << "\n";

    // Receiver
    cout << "\nEnter the received message:\n";
    cin >> received;

    if (received.length() < generator.length() ||
        received.find_first_not_of("01") != string::npos) {

        cout << "Invalid or too short received message\n";
        return 1;
    }

    temp = received;

    // Divide received message
    crcDivision(temp, generator);

    // Check whether remainder contains any 1
    bool error =
        temp.substr(temp.length() - r).find('1') != string::npos;

    if (error)
        cout << "Received polynomial contains error\n";
    else
        cout << "Received polynomial is error-free\n";

    return 0;
}
