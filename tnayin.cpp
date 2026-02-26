#include <iostream>
#include <string>
#include <sstream>
#include <cctype> // isdigit ֆունկցիայի համար

/**
 * RLE (Run-Length Encoding) Ծածկագրում
 * Կոդավորում է տողը՝ փոխարինելով կրկնվող նիշերի հաջորդականությունները (Քանակ + Նիշ) ձևաչափով։
 *
 * @param input Մուտքային տողը։
 * @return RLE կոդավորված տողը։
 */
std::string rleEncode(const std::string& input) {
    if (input.empty()) {
        return "";
    }

    std::stringstream encodedStream;
    int count = 1;
    char currentChar = input[0];

    // Սկսում ենք երկրորդ նիշից
    for (size_t i = 1; i < input.length(); ++i) {
        if (input[i] == currentChar) {
            count++;
        } else {
            // Ավելացնում ենք նախորդ հաջորդականությունը
            encodedStream << count << currentChar;
            
            // Սկսում ենք նոր հաջորդականություն
            currentChar = input[i];
            count = 1;
        }
    }

    // Ավելացնում ենք վերջին հաջորդականությունը
    encodedStream << count << currentChar;

    return encodedStream.str();
}

/**
 * RLE (Run-Length Decoding) Բացակայում
 * Բացակայում է RLE կոդավորված տողը դեպի իր սկզբնական տեսքը։
 *
 * @param encoded RLE կոդավորված տողը։
 * @return Բացակայված (դեկոդավորված) տողը։
 */
std::string rleDecode(const std::string& encoded) {
    if (encoded.empty()) {
        return "";
    }

    std::stringstream decodedStream;
    size_t i = 0;

    while (i < encoded.length()) {
        std::string countStr;
        
        // 1. Գտնել քանակը (count-ը կարող է բաղկացած լինել մեկից ավելի թվանշանից)
        while (i < encoded.length() && std::isdigit(encoded[i])) {
            countStr += encoded[i];
            i++;
        }

        if (countStr.empty()) {
            // Սխալ կոդավորում կամ վերջին նիշը առանց քանակի
            // Եթե հանդիպում է միայն նիշ, այն դարձնում ենք 1
            if (i < encoded.length() && !std::isdigit(encoded[i])) {
                decodedStream << encoded[i];
                i++;
            }
            continue; 
        }

        int count = std::stoi(countStr);
        
        // 2. Գտնել նիշը
        if (i < encoded.length()) {
            char character = encoded[i];
            
            // Կրկնել նիշը count անգամ
            for (int j = 0; j < count; ++j) {
                decodedStream << character;
            }
            i++;
        }
    }

    return decodedStream.str();
}

// --- Հիմնական Ծրագիրը (main) ---
int main() {
    // Օրինակ 1
    std::string original1 = "WWWWWWWWWWWWBWWWWWWWWWWWWBBBWWWWWWWWWWWWWWWWWWWWWWWWB";
    std::cout << "Original 1: " << original1 << std::endl;

    std::string encoded1 = rleEncode(original1);
    std::cout << "Encoded 1:  " << encoded1 << std::endl;

    std::string decoded1 = rleDecode(encoded1);
    std::cout << "Decoded 1:  " << decoded1 << std::endl;

    std::cout << "Match 1: " << (original1 == decoded1 ? "True" : "False") << "\n" << std::endl;

    // Օրինակ 2 (Թվերով քանակ)
    std::string original2 = "AAABBBCCDEEEEEEEEEEEF"; // 11 E
    std::cout << "Original 2: " << original2 << std::endl;
    
    std::string encoded2 = rleEncode(original2);
    std::cout << "Encoded 2:  " << encoded2 << std::endl; // Ելքը կլինի 3A3B2C1D11E1F

    std::string decoded2 = rleDecode(encoded2);
    std::cout << "Decoded 2:  " << decoded2 << std::endl;
    
    std::cout << "Match 2: " << (original2 == decoded2 ? "True" : "False") << std::endl;

    return 0;
}