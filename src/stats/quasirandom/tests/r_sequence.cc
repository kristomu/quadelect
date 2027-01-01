#include <gtest/gtest.h>

#include "stats/quasirandom/r_sequence.h"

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
