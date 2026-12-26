// The filters live next to main() in source.cpp, so rename that main and include the file.
#define main webcam_main
#include "source.cpp"
#undef main

#include "test.h"

// Dark left half, bright right half, one vertical edge in the middle.
static cv::Mat step_image()
{
	cv::Mat f(100, 100, CV_8UC3, cv::Scalar::all(60));
	f(cv::Rect(50, 0, 50, 100)).setTo(cv::Scalar::all(180));
	return f;
}

static int black_in_row(const cv::Mat& m, const int from, const int to)
{
	return (to - from) - cv::countNonZero(m(cv::Rect(from, 50, to - from, 1)));
}

TEST(pencil_draws_both_sides_of_an_edge)
{
	const cv::Mat p = pencil_filter(step_image());
	CHECK(black_in_row(p, 0, 50) == 3);
	CHECK(black_in_row(p, 50, 100) == 3);
}

TEST(pencil_leaves_flat_areas_white)
{
	const cv::Mat p = pencil_filter(cv::Mat(50, 50, CV_8UC3, cv::Scalar::all(99)));
	CHECK(cv::countNonZero(p) == 50 * 50);
}

TEST(pencil_matches_double_precision)
{
	cv::Mat f(80, 80, CV_8UC3);
	cv::randu(f, 0, 256);
	cv::GaussianBlur(f, f, cv::Size(9, 9), 3);
	cv::Mat blurred, gray, exact;
	cv::GaussianBlur(f, blurred, cv::Size(3, 3), 1, 1);
	cv::cvtColor(blurred, gray, cv::COLOR_BGR2GRAY);
	cv::Laplacian(gray, exact, CV_64F, 5);
	const cv::Mat want = cv::abs(exact) <= 75;
	CHECK(cv::countNonZero(want) > 0 && cv::countNonZero(want) < 80 * 80);
	CHECK(cv::countNonZero(want != pencil_filter(f.clone())) == 0);
}

TEST(cartoon_blacks_out_edges_and_keeps_the_rest)
{
	const cv::Mat c = cartoon_filter(step_image());
	CHECK(c.at<cv::Vec3b>(50, 10) == cv::Vec3b(60, 60, 60));
	CHECK(c.at<cv::Vec3b>(50, 90) == cv::Vec3b(180, 180, 180));
	CHECK(c.at<cv::Vec3b>(50, 49) == cv::Vec3b(0, 0, 0));
	CHECK(c.at<cv::Vec3b>(50, 50) == cv::Vec3b(0, 0, 0));
}

TEST(sepia_matches_the_kernel)
{
	// By hand, for B=40 G=100 R=200: 90.48, 116.16, 130.42
	const cv::Mat s = sepia_filter(cv::Mat(4, 4, CV_8UC3, cv::Scalar(40, 100, 200)));
	CHECK(s.at<cv::Vec3b>(1, 1) == cv::Vec3b(90, 116, 130));
}

int main()
{
	return run_all();
}
