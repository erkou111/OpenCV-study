#include <opencv2/opencv.hpp>
#include <iostream>
int main(int argc,char** argv) {
    try {
        if(argc!=2) { std::cerr<<"Usage: 06_image_tools image-path\n"; return 1; }
        cv::Mat image=cv::imread(argv[1]);
        if(image.empty()) { std::cerr<<"Cannot read image\n"; return 1; }
        cv::Mat resized,gray,blurred,edges;
        cv::resize(image,resized,cv::Size(),0.5,0.5,cv::INTER_AREA);
        cv::cvtColor(image,gray,cv::COLOR_BGR2GRAY);
        cv::GaussianBlur(gray,blurred,{5,5},1.2);
        cv::Canny(blurred,edges,60,150);
        std::cout<<"width="<<image.cols<<" height="<<image.rows
                 <<" channels="<<image.channels()<<'\n';
        return (cv::imwrite("resized.png",resized)&&cv::imwrite("edges.png",edges))?0:1;
    } catch(const cv::Exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
}
