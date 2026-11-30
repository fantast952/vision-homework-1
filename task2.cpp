#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

using namespace cv;
using namespace std;

int main() {
    // 1. 读取图三
    Mat img = imread("image3.jpg");
    if (img.empty()) {
        cerr << "无法读取 image3.jpg，请检查路径！" << endl;
        return -1;
    }

    // 2. 转灰度图，并使用高阈值二值化提取发光灯条
    Mat gray, binary;
    cvtColor(img, gray, COLOR_BGR2GRAY);
    
    // 阈值 200 是经验值，背景很暗，灯条很亮
    threshold(gray, binary, 200, 255, THRESH_BINARY);

    // 3. 形态学操作（闭运算），把灯条上的反光或断点连起来
    Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));
    morphologyEx(binary, binary, MORPH_CLOSE, kernel);

    // 4. 找轮廓
    vector<vector<Point>> contours;
    findContours(binary, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    // 5. 遍历轮廓，利用长宽比（Aspect Ratio）筛选灯条
    for (size_t i = 0; i < contours.size(); i++) {
        Rect rect = boundingRect(contours[i]);
        double w = rect.width;
        double h = rect.height;
        
        if (w == 0 || h == 0) continue;
        
        double aspect_ratio = h / w; // 灯条通常是细长的，高宽比很大
        
        // 过滤条件：面积要够大，长宽比在 1.5 到 10 之间（根据实际图片微调）
        if (contourArea(contours[i]) > 50 && aspect_ratio > 1.5 && aspect_ratio < 10.0) {
            // 画框（用绿色）
            rectangle(img, rect, Scalar(0, 255, 0), 2);
        }
    }

    imshow("Task 2 Result", img);
    waitKey(0);
    imwrite("result_task2.jpg", img); // 保存结果图
    return 0;
}
