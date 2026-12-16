#pragma once

#include <opencv2/core/core.hpp>


void fsiv_compute_dense_optical_flow(cv::Mat const &prev,
                                     cv::Mat const &next,
                                     cv::Mat &flow);


void fsiv_compute_optical_flow_magnitude(cv::Mat &flow, cv::Mat &mag);


cv::Mat fsiv_create_structuring_element(int ste_r, int ste_type);


void fsiv_compute_of_foreground_mask(cv::Mat const &prev, cv::Mat const &curr,
                                     cv::Mat &flow,
                                     cv::Mat &mask,
                                     const double t,
                                     const int ste_r = 0,
                                     const int ste_type = cv::MORPH_ELLIPSE,
                                     const float alpha = 0.0,
                                     cv::Mat *flow_mag_out = nullptr);


void fsiv_blur_background(cv::Mat const &input,
                          cv::Mat const &fg_mask,
                          cv::Mat &output,
                          const int blur_r = 11,
                          const int blur_type = 0);
