#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>
#include <algorithm>

// Función que convierte la imagen a HSV, aumenta la saturación y regresa a BGR
void punto2_modificar_saturacion() {
    
    // Leer imagen en formato BGR
    cv::Mat img_bgr = cv::imread("prueba.jpg");

    // Obtener dimensiones de la imagen
    int rows = img_bgr.rows;
    int cols = img_bgr.cols;

    // Mostrar dimensiones (solo para depuración)
    std::cout << "Rows: " << rows << " Cols: " << cols << std::endl;

    // Matriz para almacenar la imagen en espacio HSV
    cv::Mat img_hsv(rows, cols, CV_8UC3);



    // ================= CONVERSIÓN BGR → HSV =================
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {

            // Obtener pixel en formato BGR
            cv::Vec3b pixel_bgr = img_bgr.at<cv::Vec3b>(i, j);

            // Normalizar valores BGR al rango [0,1]
            float B = pixel_bgr[0] / 255.0;
            float G = pixel_bgr[1] / 255.0;
            float R = pixel_bgr[2] / 255.0;

            // Calcular valores máximos, mínimos y diferencia
            double Cmax = std::max(B, std::max(G, R));
            double Cmin = std::min(B, std::min(G, R));
            double Delta = Cmax - Cmin;

            float H = 0.0;

            // Calcular componente Hue (H)
            if (Delta == 0) {
                H = 0.0;
            }
            else if (Cmax == R) {
                H = 60.0 * std::fmod(((G - B) / Delta), 6);
            }
            else if (Cmax == G) {
                H = 60.0 * ((B - R) / Delta + 2);
            }
            else if (Cmax == B) {
                H = 60.0 * ((R - G) / Delta + 4);
            }

            double S;

            // Calcular Saturation (S)
            if (Cmax == 0) {
                S = 0;
            }
            else {
                S = Delta / Cmax;
            }

            // Calcular Value (V)
            double V = Cmax;

            // Guardar HSV en formato OpenCV (H en [0,179], S y V en [0,255])
            img_hsv.at<cv::Vec3b>(i, j)[0] = static_cast<unsigned char>(H / 2.0);
            img_hsv.at<cv::Vec3b>(i, j)[1] = static_cast<unsigned char>(S * 255.0);
            img_hsv.at<cv::Vec3b>(i, j)[2] = static_cast<unsigned char>(V * 255.0);
        }
    }
    // ========================================================



    // ================= MODIFICACIÓN DE SATURACIÓN =================
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {

            // Obtener pixel en HSV
            cv::Vec3b pixel_hsv = img_hsv.at<cv::Vec3b>(i, j);

            int H = pixel_hsv[0];
            int S = pixel_hsv[1];
            int V = pixel_hsv[2];

            // Aumentar saturación en 50%
            S = static_cast<int>(S * 1.5);

            // Limitar saturación al rango máximo permitido
            if (S > 255) {
                S = 255;
            }

            // Guardar el nuevo valor de saturación
            img_hsv.at<cv::Vec3b>(i, j)[0] = H;
            img_hsv.at<cv::Vec3b>(i, j)[1] = S;
            img_hsv.at<cv::Vec3b>(i, j)[2] = V;
        }
    }
    // ===============================================================



    // Matriz para almacenar la imagen convertida de nuevo a BGR
    cv::Mat img_resultado(rows, cols, CV_8UC3);

    // ================= CONVERSIÓN HSV → BGR =================
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {

            cv::Vec3b pixel_hsv = img_hsv.at<cv::Vec3b>(i, j);

            // Normalizar valores HSV
            float H = pixel_hsv[0] * 2.0f;
            float S = pixel_hsv[1] / 255.0f;
            float V = pixel_hsv[2] / 255.0f;

            // Cálculo intermedio para conversión HSV → RGB
            float C = V * S;
            float X = C * (1 - std::fabs(std::fmod(H / 60.0f, 2.0f) - 1));
            float m = V - C;

            float R1, G1, B1;

            // Seleccionar sector del círculo cromático según H
            if (H >= 0 && H < 60) {
                R1 = C; G1 = X; B1 = 0;
            }
            else if (H < 120) {
                R1 = X; G1 = C; B1 = 0;
            }
            else if (H < 180) {
                R1 = 0; G1 = C; B1 = X;
            }
            else if (H < 240) {
                R1 = 0; G1 = X; B1 = C;
            }
            else if (H < 300) {
                R1 = X; G1 = 0; B1 = C;
            }
            else {
                R1 = C; G1 = 0; B1 = X;
            }

            // Convertir a rango [0,255]
            unsigned char R = static_cast<unsigned char>((R1 + m) * 255.0f);
            unsigned char G = static_cast<unsigned char>((G1 + m) * 255.0f);
            unsigned char B = static_cast<unsigned char>((B1 + m) * 255.0f);

            // Guardar pixel en formato BGR
            img_resultado.at<cv::Vec3b>(i, j)[0] = B;
            img_resultado.at<cv::Vec3b>(i, j)[1] = G;
            img_resultado.at<cv::Vec3b>(i, j)[2] = R;
        }
    }
    // ========================================================



    // Mostrar resultados
    cv::imshow("Original", img_bgr);
    cv::imshow("Saturación Aumentada", img_resultado);
    cv::waitKey(0);
    cv::destroyAllWindows();
}
