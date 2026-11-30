#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

using namespace cv;
using namespace std;

int main() {
    // 1. 读取图二
    Mat img = imread("image2.jpg");
    if (img.empty()) {
        cerr << "无法读取 image2.jpg，请检查路径！" << endl;
        return -1;
    }

    Mat hsv;
    cvtColor(img, hsv, COLOR_BGR2HSV);

    // 2. 提取红色（红色跨越 0 和 180 两个区间）
    Mat mask_red1, mask_red2, mask_red;
    inRange(hsv, Scalar(0, 120, 70), Scalar(10, 255, 255), mask_red1);
    inRange(hsv, Scalar(170, 120, 70), Scalar(180, 255, 255), mask_red2);
    bitwise_or(mask_red1, mask_red2, mask_red);

    // 3. 提取蓝色（H 值在 100-130 左右）
    Mat mask_blue;
    inRange(hsv, Scalar(100, 100, 50), Scalar(130, 255, 255), mask_blue);

    // --- 处理红色区域 ---
    vector<vector<Point>> contours_red;
    findContours(mask_red, contours_red, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    for (size_t i = 0; i < contours_red.size(); i++) {
        if (contourArea(contours_red[i]) > 200) { // 过滤噪点
            // 获取最小外接矩形（支持旋转）
            RotatedRect rect = minAreaRect(contours_red[i]);
            Point2f pts[4];
            rect.points(pts);
            // 用黄色画框
            for (int j = 0; j < 4; j++) {
                line(img, pts[j], pts[(j + 1) % 4], Scalar(0, 255, 255), 3);
            }
        }
    }

    // --- 处理蓝色区域 ---
    vector<vector<Point>> contours_blue;
    findContours(mask_blue, contours_blue, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    for (size_t i = 0; i < contours_blue.size(); i++) {
        if (contourArea(contours_blue[i]) > 200) {
            RotatedRect rect = minAreaRect(contours_blue[i]);
            Point2f pts[4];
            rect.points(pts);
            // 用绿色画框
            for (int j = 0; j < 4; j++) {
                line(img, pts[j], pts[(j + 1) % 4], Scalar(0, 255, 0), 3);
            }
        }
    }

    imshow("Task 1 Result", img);
    waitKey(0);
    imwrite("result_task1.jpg", img); // 保存结果图
    return 0;
}
