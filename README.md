# OpenCV-C++ 学习手册

一份可离线阅读的中文 OpenCV C++ 学习手册，适合从 C++ 基础逐步学习图像处理、视频处理、几何变换、目标检测与位姿估计。

## 阅读手册

打开 [`OpenCV_C++从零入门与实战手册.html`](OpenCV_C++从零入门与实战手册.html) 即可在浏览器中阅读。左侧目录可展开和收起，支持浏览器查找（Ctrl+F）、打印或另存为 PDF（Ctrl+P）。文中的荧光笔标记保存在当前浏览器本机。

## 配套示例

`examples/` 包含六个独立的 C++17 示例程序。请分别构建和运行；不要将多个含有 `main()` 的示例合并成一个可执行程序。

依赖：CMake 3.16 或更高版本、支持 C++17 的编译器、OpenCV 4.x（需要 core、imgproc、imgcodecs、videoio、highgui、calib3d 模块）。

```bash
cd examples
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel 2
```

部分示例会打开图形窗口；视频示例需要摄像头或视频文件。详细说明请看 `使用说明.txt`，验证范围请看 `验证记录.txt`。

## 内容说明

手册包括 C++ 基础、常用 OpenCV API、项目讲解、常见问题与排查步骤。涉及真实相机的参数应使用实际标定结果；示例中的模拟参数仅用于学习和验证程序流程。
