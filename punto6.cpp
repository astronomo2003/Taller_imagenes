#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>
#include <algorithm>
#include <vector>
#include <random>

void punto6_vignette(double k = 0.4) 
{
    cv::Mat img_bgr = cv::imread("prueba.jpg");
    if (img_bgr.empty()) 
        return;

    cv::Mat img_resultado = img_bgr.clone();

    int rows = img_bgr.rows;
    int cols = img_bgr.cols;

    // PASO 1: Centro de la imagen
    double cx = cols / 2.0;
    double cy = rows / 2.0;

    // PASO 2: Distancia máxima al centro (esquina)
    double d_max = std::sqrt(cx * cx + cy * cy);

    // PASO 3: Aplicar viñeteo píxel por píxel
    for (int i = 0; i < rows; i++) 
    {
        for (int j = 0; j < cols; j++) 
        {
            double dx = j - cx;
            double dy = i - cy;
            double d  = std::sqrt(dx * dx + dy * dy);

            double d_norm = d / d_max;

            double f = 1.0 / (1.0 - k * d_norm * d_norm);

            cv::Vec3b pixel = img_bgr.at<cv::Vec3b>(i, j);

            for (int c = 0; c < 3; c++) 
            {
                double nuevo_valor = pixel[c] * f;

                if (nuevo_valor > 255.0)
                    nuevo_valor = 255.0;

                img_resultado.at<cv::Vec3b>(i, j)[c] = static_cast<uchar>(nuevo_valor);
            }
        }
    }

    cv::imshow("Original", img_bgr);
    cv::imshow("Vineteo Corregido k=" + std::to_string(k), img_resultado);

    cv::waitKey(0);
    cv::destroyAllWindows();
}
