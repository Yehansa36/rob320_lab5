#include "routines.hpp"
#include <cmath>

bool checkConventionsEquivalent(double rx, double ry, double rz,
                                RotationConvention convention1,
                                RotationConvention convention2) {
    // TODO: Create two rotation matrices from different conventions and return
    //       whether they are equivalent within a 1e-3 tolerance.
    TransformMatrix m1 = rotation3D(rx, ry, rz, convention1);
    TransformMatrix m2 = rotation3D(rx, ry, rz, convention2);

    const double tolerance = 1e-3;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (std::fabs(m1(i, j) - m2(i, j)) > tolerance) {
                return false;
            }
        }
    }
    return true;
}

bool checkFrameAPointEquivalentEigen(const TransformMatrix& T_AB,
                                     const Eigen::Vector3d &axis_BC,
                                     double angle_BC,
                                     const Eigen::Affine3d &T_eigen_AB,
                                     const Eigen::AngleAxisd &angle_axis_eigen_BC,
                                     const Eigen::Vector3d &point_C) {
    // TODO: Transform point_C back to frame A once using locally defined
    //       transfrom functions and input and once using Eigen functions and
    //       input. Return whether the transformed points are equivalent within
    //       a 1e-3 tolerance.
    Quaternion q_BC = quaternionFromAxisAngle(axis_BC, angle_BC);
    TransformMatrix R_BC = quaternionToRotation(q_BC);
    TransformMatrix transform_CA = T_AB * R_BC;

    Eigen::Vector4d point_C_homo(point_C.x(), point_C.y(), point_C.z(), 1.0);
    Eigen::Vector4d point_A_custom = transform_CA * point_C_homo;
    Eigen::Vector3d result_custom = point_A_custom.head<3>();

    Eigen::Affine3d R_eigen_BC(angle_axis_eigen_BC);
    Eigen::Affine3d transform_eigen_CA = T_eigen_AB * R_eigen_BC;
    Eigen::Vector3d result_eigen = transform_eigen_CA * point_C;

    const double tolerance = 1e-3;
    for (int i = 0; i < 3; ++i) {
        if (std::fabs(result_custom(i) - result_eigen(i)) > tolerance) {
            return false;
        }
    }
    
    return true;

}