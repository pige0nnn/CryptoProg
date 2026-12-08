#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include <cryptopp/aes.h>
#include <cryptopp/modes.h>
#include <cryptopp/osrng.h>
#include <cryptopp/pwdbased.h>
#include <cryptopp/sha.h>
#include <cryptopp/filters.h>

void print_help(const char* prog) {
    std::cout << "Использование:\n"
              << "  " << prog << " -e <вход> <выход> <пароль>  (зашифровать)\n"
              << "  " << prog << " -d <вход> <выход> <пароль>  (расшифровать)\n";
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        print_help(argv[0]);
        return 1;
    }

    std::string mode = argv[1];
    std::string input_file = argv[2];
    std::string output_file = argv[3];
    std::string password = argv[4];

    try {
        CryptoPP::byte key[CryptoPP::AES::DEFAULT_KEYLENGTH];
        CryptoPP::byte salt[16];
        CryptoPP::byte iv[CryptoPP::AES::BLOCKSIZE];
        CryptoPP::AutoSeededRandomPool prng;

        if (mode == "-e") {
            // --- ШИФРОВАНИЕ ---
            prng.GenerateBlock(salt, sizeof(salt));
            prng.GenerateBlock(iv, sizeof(iv));

            CryptoPP::PKCS12_PBKDF<CryptoPP::SHA256> pbkdf;
            pbkdf.DeriveKey(key, sizeof(key), 0,
                            (CryptoPP::byte*)password.data(), password.size(),
                            salt, sizeof(salt), 1024, 0);

            // Читаем исходный файл в память
            std::ifstream in(input_file, std::ios::binary);
            if (!in) throw std::runtime_error("Не удалось открыть входной файл");
            std::vector<CryptoPP::byte> plaintext((std::istreambuf_iterator<char>(in)),
                                                   std::istreambuf_iterator<char>());
            in.close();

            // Шифруем в память
            std::string ciphertext;
            CryptoPP::CBC_Mode<CryptoPP::AES>::Encryption enc;
            enc.SetKeyWithIV(key, sizeof(key), iv);

            CryptoPP::StringSource ss(plaintext.data(), plaintext.size(), true,
                new CryptoPP::StreamTransformationFilter(enc,
                    new CryptoPP::StringSink(ciphertext)));

            // Записываем в выходной файл: соль + IV + шифротекст
            std::ofstream out(output_file, std::ios::binary);
            if (!out) throw std::runtime_error("Не удалось создать выходной файл");
            out.write(reinterpret_cast<const char*>(salt), sizeof(salt));
            out.write(reinterpret_cast<const char*>(iv), sizeof(iv));
            out.write(ciphertext.data(), ciphertext.size());
            out.close();

            std::cout << "Зашифровано в " << output_file << std::endl;

        } else if (mode == "-d") {
            // --- РАСШИФРОВАНИЕ ---

            // Читаем весь зашифрованный файл в память
            std::ifstream in(input_file, std::ios::binary);
            if (!in) throw std::runtime_error("Не удалось открыть входной файл");
            std::vector<char> file_data((std::istreambuf_iterator<char>(in)),
                                         std::istreambuf_iterator<char>());
            in.close();

            if (file_data.size() < sizeof(salt) + sizeof(iv)) {
                throw std::runtime_error("Файл слишком мал или поврежден");
            }

            // Извлекаем соль и IV
            std::memcpy(salt, file_data.data(), sizeof(salt));
            std::memcpy(iv, file_data.data() + sizeof(salt), sizeof(iv));

            // Генерируем ключ
            CryptoPP::PKCS12_PBKDF<CryptoPP::SHA256> pbkdf;
            pbkdf.DeriveKey(key, sizeof(key), 0,
                            (CryptoPP::byte*)password.data(), password.size(),
                            salt, sizeof(salt), 1024, 0);

            // Настраиваем дешифратор
            CryptoPP::CBC_Mode<CryptoPP::AES>::Decryption dec;
            dec.SetKeyWithIV(key, sizeof(key), iv);

            // Расшифровываем
            std::string plaintext;
            size_t offset = sizeof(salt) + sizeof(iv);
            try {
                CryptoPP::StringSource ss(reinterpret_cast<CryptoPP::byte*>(file_data.data() + offset), 
                                          file_data.size() - offset, true,
                    new CryptoPP::StreamTransformationFilter(dec,
                        new CryptoPP::StringSink(plaintext)));
            } catch (const CryptoPP::Exception& e) {
                throw std::runtime_error("Ошибка расшифрования. Неверный пароль или файл поврежден.");
            }

            // Записываем результат
            std::ofstream out(output_file, std::ios::binary);
            if (!out) throw std::runtime_error("Не удалось создать выходной файл");
            out.write(plaintext.data(), plaintext.size());
            out.close();

            std::cout << "Расшифровано в " << output_file << std::endl;
        }

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
