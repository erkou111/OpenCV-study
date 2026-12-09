#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/imgcodecs.hpp>
#include <iostream>
#include <stdexcept>
#include <vector>
int main() {
    try {
        cv::Mat image(400, 600, CV_8UC3, cv::Scalar(30,30,30));
        cv::rectangle(image, {50,80}, {250,300}, {0,255,0}, cv::FILLED);
        cv::circle(image, {400,200}, 50, {0,255,0}, 3);
        cv::Mat gray, binary;
        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
        cv::threshold(gray, binary, 100, 255, cv::THRESH_BINARY);
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(binary, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
        cv::Mat result = image.clone();
        cv::drawContours(result, contours, -1, {0,0,255}, 2);
        for (const auto& contour : contours) {
            cv::Rect box = cv::boundingRect(contour);
            cv::rectangle(result, box, {255,0,0}, 2);
            std::cout << "box x=" << box.x << " y=" << box.y
                      << " w=" << box.width << " h=" << box.height << '\n';
        }
        if (contours.size() != 2) throw std::runtime_error("Expected two contours");
        if (!cv::imwrite("scene.png", image) || !cv::imwrite("gray.png", gray)
            || !cv::imwrite("binary.png", binary) || !cv::imwrite("boxes.png", result))
            throw std::runtime_error("Image write failed");
        std::cout << "OpenCV " << CV_VERSION << "; contours=" << contours.size() << '\n';
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
