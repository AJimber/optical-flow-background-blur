#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/video.hpp>

#include "common_code.hpp"

void fsiv_compute_dense_optical_flow(cv::Mat const &prev,
                                     cv::Mat const &next,
                                     cv::Mat &flow)
{
    CV_Assert(next.type() == CV_8UC1);
    CV_Assert(prev.type() == CV_8UC1);
    CV_Assert(flow.empty() || flow.type() == CV_32FC2);

    static cv::Ptr<cv::FarnebackOpticalFlow> alg;

    if(!alg)
        alg = cv::FarnebackOpticalFlow::create();

    alg->setFlags(flow.empty() ? 0 : cv::OPTFLOW_USE_INITIAL_FLOW);
    alg->calc(prev, next, flow);
    
    CV_Assert(flow.type() == CV_32FC2);
}

void fsiv_compute_optical_flow_magnitude(cv::Mat &flow, cv::Mat &mag)
{
    CV_Assert(flow.type() == CV_32FC2);

    static std::vector<cv::Mat> flow_xy;
    cv::split(flow, flow_xy);
    cv::magnitude(flow_xy[0], flow_xy[1], mag);

    CV_Assert(mag.type() == CV_32FC1);
}

cv::Mat
fsiv_create_structuring_element(int ste_r, int type)
{
    cv::Mat ste;

    ste = cv::getStructuringElement(type, cv::Size(ste_r * 2 + 1, ste_r * 2 + 1));

    return ste;
}

void fsiv_compute_of_foreground_mask(cv::Mat const &prev, cv::Mat const &curr,
                                     cv::Mat &flow,
                                     cv::Mat &mask,
                                     const double t,
                                     const int ste_r,
                                     const int ste_type,
                                     const float alpha,
                                     cv::Mat *flow_mag_out)
{
    CV_Assert(!prev.empty() && prev.size() == curr.size());
    CV_Assert(prev.type() == CV_8UC1 && prev.type() == curr.type());
    CV_Assert(mask.empty() || mask.size() == prev.size());
    CV_Assert(alpha >= 0.0 && alpha <= 1.0);
    CV_Assert(ste_type >= 0 && ste_type <= 2);
    CV_Assert(ste_r >= 0);

    fsiv_compute_dense_optical_flow(prev, curr, flow);

    cv::Mat flow_mag;
    fsiv_compute_optical_flow_magnitude(flow, flow_mag);

    if(flow_mag_out != nullptr)
        *flow_mag_out = flow_mag;

    cv::Mat current_mask;
    current_mask = flow_mag >= t;

    if(ste_r > 0)
    {
        cv::Mat ste = fsiv_create_structuring_element(ste_r, ste_type);
        cv::dilate(current_mask, current_mask, ste);
    }

    if(!mask.empty() && alpha > 0.0)
    {
        cv::addWeighted(mask, alpha, current_mask, 1.0 - alpha, 0.0, mask);
    }
    else
    {
        current_mask.copyTo(mask);
    }

    CV_Assert(mask.size() == prev.size());
    CV_Assert(mask.type() == CV_8UC1);
}

void fsiv_blur_background(cv::Mat const &input,
                          cv::Mat const &fg_mask,
                          cv::Mat &output,
                          const int blur_r,
                          const int blur_type)
{
    CV_Assert(input.size() == fg_mask.size());
    CV_Assert(fg_mask.type() == CV_8UC1);

    if(blur_type)
    {
        cv::GaussianBlur(input, output, cv::Size(2 * blur_r + 1, 2 * blur_r + 1), 0.0);
    }
    else
    {
        cv::blur(input, output, cv::Size(2 * blur_r + 1, 2 * blur_r + 1));
    }

    input.copyTo(output, fg_mask);

    CV_Assert(output.type() == input.type());
    CV_Assert(output.size() == input.size());
}
