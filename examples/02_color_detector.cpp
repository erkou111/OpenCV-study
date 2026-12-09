#include <opencv2/opencv.hpp>
#include <iostream>
#include <stdexcept>
#include <vector>
int main(int argc, char** argv) {
    try {
        cv::Mat image;
        const bool synthetic = argc < 2;
        if (synthetic) {
            image = cv::Mat(400,600,CV_8UC3,cv::Scalar(25,25,25));
            cv::circle(image,{200,200},60,{0,0,255},cv::FILLED);
            cv::rectangle(image,{370,120},{480,260},{255,0,0},cv::FILLED);
        } else image = cv::imread(argv[1]);
        if (image.empty()) throw std::runtime_error("Cannot read input image");
        cv::Mat hsv, low, high, mask;
        cv::cvtColor(image,hsv,cv::COLOR_BGR2HSV);
        cv::inRange(hsv,cv::Scalar(0,100,80),cv::Scalar(10,255,255),low);
        cv::inRange(hsv,cv::Scalar(170,100,80),cv::Scalar(179,255,255),high);
        cv::bitwise_or(low,high,mask);
        cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE,{3,3});
        cv::morphologyEx(mask,mask,cv::MORPH_OPEN,kernel);
        cv::morphologyEx(mask,mask,cv::MORPH_CLOSE,kernel);
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(mask,contours,cv::RETR_EXTERNAL,cv::CHAIN_APPROX_SIMPLE);
        int count = 0;
        for (const auto& contour : contours) {
            if (cv::contourArea(contour) < 300) continue;
            const cv::Rect box = cv::boundingRect(contour);
            const cv::Point2f center(box.x+box.width/2.f,box.y+box.height/2.f);
            cv::rectangle(image,box,{0,255,0},2);
            cv::circle(image,center,4,{255,255,255},cv::FILLED);
            std::cout << "target center: " << center << '\n';
            ++count;
        }
        if (synthetic && count != 1) throw std::runtime_error("Expected one red target");
        if (!cv::imwrite("red-mask.png",mask) || !cv::imwrite("red-result.png",image))
            throw std::runtime_error("Image write failed");
        std::cout << "detections=" << count << '\n';
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
