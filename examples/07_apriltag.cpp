#include <opencv2/core/version.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>

#if CV_VERSION_MAJOR == 4 && CV_VERSION_MINOR < 7
#include <opencv2/aruco.hpp>
#else
#include <opencv2/objdetect/aruco_detector.hpp>
#endif

#include <exception>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    constexpr int tagId = 2;
    try {
        if (argc > 2) {
            std::cerr << "Usage: 07_apriltag [make | camera-index]\n";
            return 1;
        }
        const std::string command = argc == 2 ? argv[1] : "";
        const auto dictionary =
            cv::aruco::getPredefinedDictionary(cv::aruco::DICT_APRILTAG_36h11);

        if (command == "make") {
            cv::Mat tag;
#if CV_VERSION_MAJOR == 4 && CV_VERSION_MINOR < 7
            cv::aruco::drawMarker(dictionary, tagId, 400, tag);
#else
            cv::aruco::generateImageMarker(dictionary, tagId, 400, tag);
#endif
            cv::Mat printable;
            cv::copyMakeBorder(tag, printable, 80, 80, 80, 80,
                               cv::BORDER_CONSTANT, cv::Scalar(255));
            if (!cv::imwrite("tag2.png", printable)) {
                std::cerr << "Could not save tag2.png\n";
                return 1;
            }
            std::cout << "Saved tag2.png\n";
            return 0;
        }

        int cameraIndex = 0;
        if (argc == 2) {
            std::size_t parsed = 0;
            cameraIndex = std::stoi(command, &parsed);
            if (parsed != command.size() || cameraIndex < 0) {
                std::cerr << "Usage: 07_apriltag [make | camera-index]\n";
                return 1;
            }
        }
        cv::VideoCapture camera(cameraIndex);
        if (!camera.isOpened()) {
            std::cerr << "Could not open camera " << cameraIndex << '\n';
            return 1;
        }
#if CV_VERSION_MAJOR > 4 || CV_VERSION_MINOR >= 7
        const cv::aruco::ArucoDetector detector(dictionary);
#endif

        cv::Mat frame;
        while (camera.read(frame) && !frame.empty()) {
            std::vector<int> ids;
            std::vector<std::vector<cv::Point2f>> corners;
#if CV_VERSION_MAJOR == 4 && CV_VERSION_MINOR < 7
            cv::aruco::detectMarkers(frame, dictionary, corners, ids);
#else
            detector.detectMarkers(frame, corners, ids);
#endif
            std::string status = "No tag";
            if (!ids.empty()) {
                cv::aruco::drawDetectedMarkers(frame, corners, ids);
                status = "ID: " + std::to_string(ids.front());
            }
            cv::putText(frame, status, {15, 35}, cv::FONT_HERSHEY_SIMPLEX,
                        0.9, {0, 255, 0}, 2);
            cv::imshow("AprilTag demo", frame);
            if (cv::waitKey(1) == 27) break;
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
