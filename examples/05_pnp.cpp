#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
int main() {
    // 仅用于理解和验证 API。真实相机必须标定，不可照抄内参。
    cv::Mat K=(cv::Mat_<double>(3,3)<<800,0,320,0,800,240,0,0,1);
    cv::Mat D=cv::Mat::zeros(1,5,CV_64F);
    // 物体坐标单位为米，六个非共面点，绕开平面多解的入门干扰。
    std::vector<cv::Point3f> object{{0,0,0},{0.2f,0,0},{0.2f,0.1f,0},
        {0,0.1f,0},{0,0,0.1f},{0.2f,0.1f,0.1f}};
    cv::Mat trueR=(cv::Mat_<double>(3,1)<<0.1,-0.2,0.05);
    cv::Mat trueT=(cv::Mat_<double>(3,1)<<0.03,-0.02,2.0);
    std::vector<cv::Point2f> pixels;
    cv::projectPoints(object,trueR,trueT,K,D,pixels);
    cv::Mat rvec,tvec;
    if (!cv::solvePnP(object,pixels,K,D,rvec,tvec,false,cv::SOLVEPNP_ITERATIVE)) return 1;
    std::vector<cv::Point2f> reprojection;
    cv::projectPoints(object,rvec,tvec,K,D,reprojection);
    double squared=0;
    for(size_t i=0;i<pixels.size();++i) {
        const double e=cv::norm(pixels[i]-reprojection[i]); squared+=e*e;
    }
    const double rmse=std::sqrt(squared/pixels.size());
    std::cout<<"tvec (meters): "<<tvec.t()<<"\nreprojection RMSE: "<<rmse<<" px\n";
    return cv::norm(tvec-trueT)<0.001 && rmse<0.01 ? 0 : 1;
}
