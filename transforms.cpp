#include "transforms.hpp"
#include <cmath>


TransformMatrix rotation3DXAxis(double angle) {
    // TODO: Create a rotation matrix for rotating around the X axis.
    TransformMatrix M = TransformMatrix::Identity();
    double c = std::cos(angle);
    double s = std::sin(angle);

    M(0, 0) = 1.0;
    M(1, 1) = c;
    M(1, 2) = -s;
    M(2, 1) = s;
    M(2, 2) = c;

    return M;
    
}

TransformMatrix rotation3DYAxis(double angle) {
    // TODO: Create a rotation matrix for rotating around the Y axis.
    TransformMatrix M = TransformMatrix::Identity();
    double c = std::cos(angle);
    double s = std::sin(angle);

    M(0, 0) = c;
    M(0, 2) = s;
    M(1, 1) = 1.0;
    M(2, 0) = -s;
    M(2, 2) = c;

    return M;

}

TransformMatrix rotation3DZAxis(double angle) {
    // TODO: Create a rotation matrix for rotating around the Z axis.
    TransformMatrix M = TransformMatrix::Identity();
    double c = std::cos(angle);
    double s = std::sin(angle);

    M(0, 0) = c;
    M(0, 1) = -s;
    M(1, 0) = s;
    M(1, 1) = c;
    M(2, 2) = 1.0;

    return M;
}

TransformMatrix rotation3D(double rx, double ry, double rz,
                           RotationConvention convention) {
    // TODO: Create a rotation matrix for a full rotation via the given
    //       convention. (Order represents multiplication right to left.)
    TransformMatrix Rx = rotation3DXAxis(rx);
    TransformMatrix Ry = rotation3DYAxis(ry);
    TransformMatrix Rz = rotation3DZAxis(rz);

    TransformMatrix result;
    switch (convention) {
        case RotationConvention::XYZ:
        result = Rz * Ry * Rx;
        break;

        case RotationConvention::XZY:
        result = Ry * Rz * Rx;
        break;

        case RotationConvention::YXZ:
        result = Rz * Rx * Ry;
        break;

        case RotationConvention::YZX:
        result = Rx * Rz * Ry;
        break;

        case RotationConvention::ZXY:
        result = Ry * Rx * Rz;
        break;

        case RotationConvention::ZYX:
        result = Rx * Ry * Rz;
        break;

        default:
        result = TransformMatrix::Identity();
    }

    return result;
    
}

TransformMatrix rotationInverse(const TransformMatrix& rotation_matrix) {
    // TODO: Return the inverse of the given matrix, assuming the input is a valid
    //       rotation matrix. You should not need to used matrix inversion.
    // For an orthonormal rotation matrix, the inverse is the transpose.
    return rotation_matrix.transpose();
}

TransformMatrix translation3D(double tx, double ty, double tz) {
    // TODO: Create a matrix that applies the specified translation.
    TransformMatrix M = TransformMatrix::Identity();
    M(0, 3) = tx;
    M(1, 3) = ty;
    M(2, 3) = tz;
    
    return M;
}

TransformMatrix translationInverse(const TransformMatrix& translation_matrix) {
    // TODO: Return the inverse of the given matrix, assuming it is a valid
    //       translation matrix. You should not need to use matrix inversion.
    TransformMatrix M = TransformMatrix::Identity();
    M(0, 3) = -translation_matrix(0, 3);
    M(1, 3) = -translation_matrix(1, 3);
    M(2, 3) = -translation_matrix(2, 3);
    
    return M;
}

TransformMatrix affineTransform3D(double tx, double ty, double tz,
                                  double rx, double ry, double rz,
                                  RotationConvention convention) {
    // TODO: Create a matrix that applies both a translation and a rotation.
    //       Rotate then translate!!!
    TransformMatrix R = rotation3D(rx, ry, rz, convention);
    TransformMatrix T = translation3D(tx, ty, tz);

    return T * R;
}

TransformMatrix affineInverse(const TransformMatrix& affine_matrix) {
    // TODO: Return the inverse of the given matrix, assuming it is a valid
    //       affine transformation matrix. You should not need to use matrix
    //       inversion.
    TransformMatrix M_inverse = TransformMatrix::Identity();

    Eigen::Matrix3d R = affine_matrix.block<3, 3>(0,0);
    Eigen::Matrix3d R_T = R.transpose();

    M_inverse.block<3, 3>(0, 0) = R_T;

    Eigen::Vector3d t = affine_matrix.block<3, 1>(0, 3);

    Eigen::Vector3d t_inverse = -R_T * t;

    M_inverse(0, 3) = t_inverse(0);
    M_inverse(1, 3) = t_inverse(1);
    M_inverse(2, 3) = t_inverse(2);

    return M_inverse;
}

Quaternion quaternionFromAxisAngle(const Eigen::Vector3d& axis, double angle) {
    // TODO: Create a quaternion representing this axis-angle rotation.
    double half_angle = angle / 2.0;
    double s_half = std::sin(half_angle);
    double c_half = std::cos(half_angle);

    Eigen::Vector3d normalized_axis = axis.normalized();

    Quaternion q;
    q.w = c_half;
    q.x = s_half * normalized_axis.x();
    q.y = s_half * normalized_axis.y();
    q.z = s_half * normalized_axis.z();
    return q;
}

Quaternion quaternionMultiply(const Quaternion& q1, const Quaternion& q2) {
    // TODO: Return the product of these two quaternions.
    Quaternion result;

    result.w = q1.w * q2.w - q1.x * q2.x - q1.y * q2.y - q1.z * q2.z;
    result.x = q1.w * q2.x + q1.x * q2.w + q1.y * q2.z - q1.z * q2.y;
    result.y = q1.w * q2.y - q1.x * q2.z + q1.y * q2.w + q1.z * q2.x;
    result.z = q1.w * q2.z + q1.x * q2.y - q1.y * q2.x + q1.z * q2.w;

    return result;
}


TransformMatrix quaternionToRotation(const Quaternion& q) {
    // TODO: Convert the given quaternion to a 4x4 rotation matrix.
   
    TransformMatrix M = TransformMatrix::Identity();

    double w = q.w, x = q.x, y = q.y, z = q.z;

    M(0, 0) = 1.0 - 2.0 * (y*y+z*z);
    M(0, 1) = 2.0 * (x*y-w*z);
    M(0, 2) = 2.0 * (x*z+w*y);

    M(1, 0) = 2.0 * (x*y+w*z);
    M(1, 1) = 1.0 - 2.0 * (x*x+z*z);
    M(1, 2) = 2.0 * (y*z-w*x);

    M(2, 0) = 2.0 *(x*z-w*y);
    M(2, 1) = 2.0 * (y*z+w*x);
    M(2, 2) = 1.0 - 2.0 * (x*x+y*y);

    return M;

}

