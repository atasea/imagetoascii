#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>

int main(int argc, char *argv[]) {
    if (argc!=2)
    {
        std::cout << "Usage: .\\build\\Debug\\ascii_app.exe image" << std::endl;
        return 1;
    }
    
    cv::Mat color_img = cv::imread(argv[1]);
    cv::Mat gray_img;

    // Convert BGR (OpenCV default) to GRAY
    cv::cvtColor(color_img, gray_img, cv::COLOR_BGR2GRAY);
    cv::Mat img;
    cv::resize(gray_img,img, cv::Size(250,125),0,0,cv::INTER_AREA);

    int w=img.cols;
    int h=img.rows;
    std::cout << "rows: " << h << "cols: " << w << std::endl;
    const std::string ramp= " .:-=+*#%@";
    const int mi = ramp.length() - 1;
    std::ofstream file("Mona_Lisa.txt");

    if (!file)
    {
        std::cout << "there has been an error creating a txt file" << std::endl;
        return 1;
    }
    int c=0;
    for (int y=0; y<h;y++)
    {
        for (int x=0; x<w;x++)
        {   
            if (c==w)
            {
                file << "\n";
                c=0;
            }
            uchar pv=img.at<uchar>(y,x);
            int index = pv * mi / 255;
            file << ramp[index];
            c++;

        }
    }
    file.close();
    return 0;
}
// grasyscale it
// assign according to the brightness
// .\build\Debug\ascii_app.exe
//"$@B%8&WM#*oahkbdpqwmZO0QLCJUYXzcvunxrjft/\\|()1{}[]?-_+~<>i!lI;:,\"^`'. "