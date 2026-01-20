#include <iostream>
#include <fstream>


class Address {
private:
    std::string city{};
    std::string street{};
    int houseNumber{};
    int flatNumber{};

public:

    Address(std::string city, std::string street, int houseNumber, int flatNumber) 
        : city(city), street(street), houseNumber(houseNumber), flatNumber(flatNumber) {
    }
    Address() {}

    

    std::string getAddress() {
        {
            return city + ", " + street + ", " + std::to_string(houseNumber) + ", " + std::to_string(flatNumber);
        }
    }

    std::string getCity() {
        return city;
    }
};

void sort(Address* addresses, int block_size) {
    for (int i = 0; i < block_size - 1; i++) {
        for (int j = 0; j < block_size - i - 1; j++) {
            if (addresses[j].getCity() > addresses[j + 1].getCity()) {
                Address temp = addresses[j];
                addresses[j] = addresses[j + 1];
                addresses[j + 1] = temp;
            }
        }
    }
}

int main() {
    int block_size {};
    
    std::ifstream fin("in.txt");
    if (!fin.is_open()) {
        std::cout << "Не удалось открыть файл in.txt!" << std::endl;
        return 1;
    }

    fin >> block_size;

    Address* addresses = new Address[block_size];

    for (int i = 0; i < block_size; i++) {
        std::string city{};
        std::string street{};
        int houseNumber{};
        int flatNumber{};

        fin >> city >> street >> houseNumber >> flatNumber;

        addresses[i] = Address(city, street, houseNumber, flatNumber);
    }

    fin.close();

    std::ofstream fout("out.txt");
    if (!fout.is_open()) {
        std::cout << "Не удалось открыть файл out.txt!" << std::endl;
        return 1;
    }

    sort(addresses, block_size);

    fout << block_size << std::endl;

    for (int i = 0; i < block_size; i++) {
        fout << addresses[i].getAddress() << std::endl;
    }

    fout.close();

    delete[] addresses;
    return 0;
}
