#define _CRT_SECURE_NO_WARNINGS 

#include <iostream>
#include <string>
#include "qrcodegen.hpp"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

using namespace qrcodegen;
using namespace std;

int main()
{
    string Link = "https://www.youtube.com/watch?v=slGrHITJ1EI&list=RDslGrHITJ1EI&start_radio=1";

    QrCode CodulMeuQr = QrCode::encodeText(Link.c_str(), QrCode::Ecc::MEDIUM);

    int qrSize = CodulMeuQr.getSize();

    int scale = 5;
    int border = 2;

    // CALCULUL CORECT AL DIMENSIUNILOR
    int latime = (qrSize + border * 2) * scale;  // Câți pixeli are o latură (ex: 245)
    int numarTotalPixeli = latime * latime;       // Câți pixeli are TOATĂ poza (ex: 60.025)

    // Alocăm exact numărul total de pixeli
    unsigned char* imagine = new unsigned char[numarTotalPixeli];

    // Punem fundal ALB (255) peste tot
    for (int i = 0; i < numarTotalPixeli; ++i)
        imagine[i] = 255;

    for (int y = 0; y < qrSize; y++)
    {
        for (int x = 0; x < qrSize; x++)
        {
            if (CodulMeuQr.getModule(x, y))
            {
                for (int dy = 0; dy < scale; dy++)
                {
                    for (int dx = 0; dx < scale; dx++)
                    {
                        int pixelX = (x + border) * scale + dx;
                        int pixelY = (y + border) * scale + dy;

                        // FORMULA CORECTĂ: înmulțim cu LĂȚIMEA unei linii, nu cu totalul!
                        int index = pixelY * latime + pixelX;

                        if (index >= 0 && index < numarTotalPixeli)
                        {
                            imagine[index] = 0; // 0 înseamnă pixel negru
                        }
                    }
                }
            }
        }
    }

    // O linie are exact atâția octeți cât este lățimea ei
    int bytesPerLine = latime * 1;

    // Salvăm poza folosind dimensiunea corectă (latime x latime)
    if (stbi_write_png("qrcode.png", latime, latime, 1, imagine, bytesPerLine))
        cout << "Codul QR il gasesti in folder salvat cu numele qrcode.png =)\n";

    delete[] imagine;

    return 0;
}