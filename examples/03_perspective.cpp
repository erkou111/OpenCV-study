#include <opencv2/opencv.hpp>
#include <vector>
#include <iostream>
int main() {
    cv::Mat scene(480,640,CV_8UC3,cv::Scalar(30,30,30));
    // 同一顺序：左上、右上、右下、左下。真实项目需检测这些角点。
    std::vector<cv::Point2f> src{{130,60},{530,100},{570,400},{70,420}};
    std::vector<cv::Point> polygon;
    for (const auto& p : src) polygon.emplace_back(cvRound(p.x),cvRound(p.y));
    cv::fillConvexPoly(scene,polygon,cv::Scalar(230,230,230));
    cv::putText(scene,"PAPER",{180,260},cv::FONT_HERSHEY_SIMPLEX,2,{0,0,0},3);
    std::vector<cv::Point2f> dst{{0,0},{399,0},{399,299},{0,299}};
    cv::Mat H = cv::getPerspectiveTransform(src,dst), result;
    cv::warpPerspective(scene,result,H,{400,300});
    std::vector<cv::Point2f> mapped;
    cv::perspectiveTransform(src,mapped,H);
    double maxError = 0;
    for (size_t i=0;i<dst.size();++i) maxError=std::max(maxError,cv::norm(mapped[i]-dst[i]));
    std::cout << "corner mapping error=" << maxError << '\n';
    if (maxError>0.01) return 1;
    return (cv::imwrite("paper-input.png",scene) && cv::imwrite("paper-flat.png",result)) ? 0 : 1;
}
