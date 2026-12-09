#include <opencv2/opencv.hpp>
#include <iostream>
int main(int argc, char** argv) {
    try {
        cv::VideoCapture cap;
        if (argc>1) cap.open(argv[1]); else cap.open(0);
        if (!cap.isOpened()) { std::cerr << "Cannot open camera/video\n"; return 1; }
        cv::Mat frame;
        while (cap.read(frame) && !frame.empty()) {
            cv::Mat gray, blurred, edges;
            cv::cvtColor(frame,gray,cv::COLOR_BGR2GRAY);
            cv::GaussianBlur(gray,blurred,{5,5},1.2);
            cv::Canny(blurred,edges,60,150);
            cv::imshow("Original",frame);
            cv::imshow("Edges",edges);
            const int key = cv::waitKey(1) & 0xff;
            if (key==27 || key=='q') break;
        }
        cap.release();
        cv::destroyAllWindows();
    } catch (const cv::Exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
