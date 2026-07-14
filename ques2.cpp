#include <iostream>
#include <cmath>
#include <iomanip>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// 机械臂参数定义
struct Params {
    const double L1 = 314.93;   // UPPERARM 
    const double L2 = 340.0;    // FOREARM 
    const double L3 = 183.71;   // GRIPPER 
    const double J1H = 121.5;   
    const double J1L = 150.54;  
    const double J1R = 47.4482; 
};

class KSolver {
private:
    Params p;
    double deg2rad(double deg) { return deg * M_PI / 180.0; }
    double rad2deg(double rad) { return rad * 180.0 / M_PI; }

public:
    // 问题一
    void solveFK(double platform, double t0_deg, double t1_deg, double t2_deg, double t3_deg) {
        double t0 = deg2rad(t0_deg);
        double t1 = deg2rad(t1_deg);
        double t2 = deg2rad(t2_deg);
        double t3 = deg2rad(t3_deg);

        //计算肩部关节Joint_1的坐标
        double x1 = p.J1L * cos(t0) - p.J1R * sin(t0);
        double y1 = p.J1L * sin(t0) + p.J1R * cos(t0);
        double z1 = platform + p.J1H;

        //计算各连杆在平面内的投影
        double r_upper = p.L1 * sin(t1);
        double z_upper = -p.L1 * cos(t1);

        double phi2 = t1 + t2; // 绝对角度
        double r_fore = p.L2 * sin(phi2);
        double z_fore = -p.L2 * cos(phi2);

        double phi3 = phi2 + t3;
        double r_grip = p.L3 * sin(phi3);
        double z_grip = -p.L3 * cos(phi3);

        //累加得到末端坐标
        double total_R = r_upper + r_fore + r_grip;
        double target_x = x1 + total_R * cos(t0);
        double target_y = y1 + total_R * sin(t0);
        double target_z = z1 + z_upper + z_fore + z_grip;

		// 输出结果
        std::cout << "当关节角为 (" << t0_deg << ", " << t1_deg << ", " << t2_deg << ", " << t3_deg << ") 时" << std::endl;
        std::cout << "末端坐标 (x, y, z): ("
            << std::fixed << std::setprecision(2)
            << target_x << ", " << target_y << ", " << target_z << ")" << std::endl;
    }

    // 问题二
    void solveIK(double tx, double ty, double tz, double platform) {
        //求解Joint_0
        double dist_xy = sqrt(tx * tx + ty * ty);
        double phi_target = atan2(ty, tx);
        double alpha = asin(p.J1R / dist_xy);
        double t0 = phi_target - alpha;

        //映射到R-Z平面
        // 计算 Joint_1 的坐标
        double x1 = p.J1L * cos(t0) - p.J1R * sin(t0);
        double y1 = p.J1L * sin(t0) + p.J1R * cos(t0);
        double z1 = platform + p.J1H;

        double delta_x = tx - x1;
        double delta_y = ty - y1;
        double R = sqrt(delta_x * delta_x + delta_y * delta_y);
        double Z = tz - z1;

        //假设末端执行器水平phi3=90度
        double phi3 = deg2rad(90.0);
        double r_wrist = R - p.L3 * sin(phi3);
        double z_wrist = Z + p.L3 * cos(phi3);

        //余弦定理求解
        double d_sq = r_wrist * r_wrist + z_wrist * z_wrist;
        double d = sqrt(d_sq);

        double cos_t2 = (d_sq - p.L1 * p.L1 - p.L2 * p.L2) / (2 * p.L1 * p.L2);
        double t2 = acos(cos_t2);

        double beta = atan2(r_wrist, -z_wrist); //Z轴向下为负
        double psi = acos((p.L1 * p.L1 + d_sq - p.L2 * p.L2) / (2 * p.L1 * d));
        double t1 = beta - psi;
        std::cout << "Joint_0: " << rad2deg(t0) << " 度" << std::endl;
        std::cout << "Joint_1: " << rad2deg(t1) << " 度" << std::endl;
        std::cout << "Joint_2: " << rad2deg(t2) << " 度" << std::endl;
    }
};

int main() {
    KSolver solver;
    solver.solveFK(700, 23.5, 45, 37, 143);
    solver.solveIK(390, 721, 1005, 504);
    return 0;
}