#include "ros/ros.h"
#include "ball_chaser/DriveToTarget.h"
#include <sensor_msgs/Image.h>

// Servis çağrıları için global bir istemci (client) tanımlıyoruz
ros::ServiceClient client;

// Robotu istenen hızlarda sürmek için command_robot servisini çağıran fonksiyon
void drive_robot(float lin_x, float ang_z)
{
    ball_chaser::DriveToTarget srv;
    srv.request.linear_x = lin_x;
    srv.request.angular_z = ang_z;
    
    if (!client.call(srv)) {
        ROS_ERROR("Failed to call service command_robot");
    }
}

// Kameradan sürekli görüntü alan ve topu arayan callback fonksiyonu
void process_image_callback(const sensor_msgs::Image img)
{
    int white_pixel = 255;
    bool ball_found = false;
    int column = 0;

    // Görüntüdeki her bir pikseli RGB olarak tara (3'er 3'er atlayarak)
    for (int i = 0; i < img.height * img.step; i += 3) {
        if (img.data[i] == white_pixel && img.data[i+1] == white_pixel && img.data[i+2] == white_pixel) {
            column = i % img.step; // Beyaz pikselin hangi sütunda olduğunu bul
            ball_found = true;
            break;
        }
    }

    // Topun konumuna göre yön belirle ve robotu sür
    if (ball_found) {
        if (column < img.step / 3) {
            drive_robot(0.0, 0.5); // Top solda: Sola dön
        } else if (column > (img.step * 2) / 3) {
            drive_robot(0.0, -0.5); // Top sağda: Sağa dön
        } else {
            drive_robot(0.5, 0.0); // Top ortada: İleri git
        }
    } else {
        drive_robot(0.0, 0.0); // Top yoksa dur
    }
}

int main(int argc, char** argv)
{
    // ROS düğümünü başlat
    ros::init(argc, argv, "process_image");
    ros::NodeHandle n;

    // Servis istemcisini tanımla
    client = n.serviceClient<ball_chaser::DriveToTarget>("/ball_chaser/command_robot");

    // Kameradan gelen görüntüleri dinleyen subscriber (abone)
    ros::Subscriber sub1 = n.subscribe("/camera/rgb/image_raw", 10, process_image_callback);

    ros::spin();

    return 0;
}
