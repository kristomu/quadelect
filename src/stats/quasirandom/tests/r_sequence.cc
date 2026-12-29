#include <cmath>

#include <gtest/gtest.h>

#include "stats/quasirandom/r_sequence.h"
#include "stats/distributions/gaussian.h"

TEST(RSequence, ScalarQueriesMatchCoordinates) {
	for (size_t dimension : {1u, 2u, 5u}) {
		r_sequence scalar(dimension), vector(dimension);

		for (size_t i = 0; i < 20; ++i) {
			const auto expected = vector.get_coordinate(dimension);
			scalar.start_query();
			EXPECT_EQ(scalar.cur(), expected);
			for (double value : expected) {
				EXPECT_DOUBLE_EQ(scalar.next_double(), value);
			}
			scalar.end_query();
		}
	}
}

TEST(RSequence, ScalarQueriesConsumeExactlyOnePoint) {
	r_sequence sequence(2);
	EXPECT_THROW(sequence.next_double(), std::logic_error);

	sequence.start_query();
	EXPECT_NO_THROW(sequence.next_double());
	EXPECT_THROW(sequence.end_query(), std::logic_error);
	EXPECT_THROW(sequence.start_query(), std::logic_error);
	EXPECT_NO_THROW(sequence.next_double());
	EXPECT_NO_THROW(sequence.end_query());
	EXPECT_THROW(sequence.next_double(), std::logic_error);

	EXPECT_NO_THROW(sequence.start_query());
	EXPECT_DOUBLE_EQ(sequence.next_double(), sequence.cur()[0]);
	EXPECT_DOUBLE_EQ(sequence.next_double(), sequence.cur()[1]);
	EXPECT_NO_THROW(sequence.end_query());
}

TEST(RSequence, GaussianSamplingUsesTheShiftedCoordinates) {
	r_sequence scalar(2), vector(2);
	const gaussian_dist gaussian;

	for (size_t i = 0; i < 20; ++i) {
		const auto expected = vector.get_coordinate(2);
		const auto sample = gaussian.get_2D(1.0, scalar);
		// The standard normal CDF inverts the quantile transform.
		// Allow approximation error in the existing transform; a missing
		// shift changes these probabilities by 0.5, not a rounding error.
		EXPECT_NEAR(0.5 * std::erfc(-sample.first / std::sqrt(2.0)),
			expected[0], 1e-3);
		EXPECT_NEAR(0.5 * std::erfc(-sample.second / std::sqrt(2.0)),
			expected[1], 1e-3);
	}
}
