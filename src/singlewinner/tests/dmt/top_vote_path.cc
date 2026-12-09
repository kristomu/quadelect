// Top Vote Path tests from the Python setting

#include <vector>

#include <gtest/gtest.h>

#include "singlewinner/dmt/top_vote_path.h"

#include "tools/ballot_tools.h"
#include "tools/test_tools/interpret.h"

TEST(TopVotePath, SingleWinnerUnanimity) {
	std::shared_ptr<top_vote_path> tvp = std::make_shared<top_vote_path>();

	std::vector<size_t> desired_winners = {0};

	EXPECT_EQ(
		interpret_ballots_get_winners(tvp,
	{"1: A>B>C"}),
	desired_winners);
}

// The following examples are from the Python implementation.

TEST(TopVotePath, CondorcetCycle) {
	std::vector<std::string> election = {
		"65: A > B > C",
		"50: B > C > A",
		"45: C > A > B"
	};

	// May need a way to deal with that there's no canonical
	// ordering of tied candidates (e.g. is it A > B = C or A > C = B?)
	// perhaps by transforming the desired outcome to an ordering first...
	// TODO
	std::string desired_outcome = "A > C = B";

	std::shared_ptr<top_vote_path> tvp = std::make_shared<top_vote_path>();

	EXPECT_EQ(
		interpret_ballots_get_social_ordering(tvp,
			election),
		desired_outcome);
}

TEST(TopVotePath, DiffersFromIFPP) {
	std::vector<std::string> election = {
		"3: A > B > C",
		"1: B > A > C",
		"1: B > C > A",
		"3: C > A > B"
	};

	std::string desired_outcome = "A > C = B";

	std::shared_ptr<top_vote_path> tvp = std::make_shared<top_vote_path>();

	EXPECT_EQ(
		interpret_ballots_get_social_ordering(tvp,
			election),
		desired_outcome);
}

TEST(TopVotePath, DiffersFromIRVFour) {

	std::vector<std::string> election = {
		"1: A > D > C > B",
		"1: B > D > A > C",
		"1: C > A > D > B",
		"1: C > B > D > A",
		"1: D > B > C > A"
	};

	std::string desired_outcome = "C > D = B = A";

	std::shared_ptr<top_vote_path> tvp = std::make_shared<top_vote_path>();

	EXPECT_EQ(
		interpret_ballots_get_social_ordering(tvp,
			election),
		desired_outcome);
}

TEST(TopVotePath, DiffersFromDAC) {

	/*
	differs_from_dac = [
	[3, [0, 1, 2]],
	[2, [0, 2, 1]],
	[1, [1, 0, 2]],
	[5, [1, 2, 0]],
	[2, [2, 0, 1]]]
	I'm getting a wrong result here... It's a legitimate bug.
	*/

	std::vector<std::string> election = {
		"3: A > B > C",
		"2: A > C > B",
		"1: B > A > C",
		"5: B > C > A",
		"2: C > A > B"
	};

	std::string desired_outcome = "A > B > C";

	std::shared_ptr<top_vote_path> tvp = std::make_shared<top_vote_path>();

	EXPECT_EQ(
		interpret_ballots_get_social_ordering(tvp,
			election),
		desired_outcome);
}
