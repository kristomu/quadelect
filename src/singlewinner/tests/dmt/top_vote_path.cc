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

TEST(TopVotePath, Inconclusive) {

	// Should give a tie, A = B = C

	std::vector<std::string> election = {
		"3: A > B > C",
		"2: B > A > C",
		"1: B > C > A",
		"3: C > B > A"
	};

	std::string desired_outcome = "C = B = A";

	std::shared_ptr<top_vote_path> tvp = std::make_shared<top_vote_path>();

	EXPECT_EQ(
		interpret_ballots_get_social_ordering(tvp,
			election),
		desired_outcome);
}

TEST(TopVotePath, NoEarlyStopping) {

	// Detect incorrect recursion rules.

	std::vector<std::string> election = {
		"1: A > C > E > B > D",
		"2: A > E > B > C > D",
		"1: B > C > D > E > A",
		"1: C > B > D > E > A",
		"1: C > D > A > B > E",
		"1: E > B > D > C > A"
	};

	std::string desired_outcome = "A > C > E = D = B";

	std::shared_ptr<top_vote_path> tvp = std::make_shared<top_vote_path>();

	EXPECT_EQ(
		interpret_ballots_get_social_ordering(tvp,
			election),
		desired_outcome);
}

TEST(TopVotePath, MistakenTransitivity) {
	// Test an attempt to incorrectly make use of transitivity
	// in get_path_matrix.

	std::vector<std::string> election = {
		"2: B > A > C > D",
		"1: B > D > A > C",
		"2: D > B > C > A"
	};

	std::string desired_outcome = "B > D > C = A";

	std::shared_ptr<top_vote_path> tvp = std::make_shared<top_vote_path>();

	EXPECT_EQ(
		interpret_ballots_get_social_ordering(tvp,
			election),
		desired_outcome);
}

TEST(TopVotePath, PluralityFailure) {
	// Test/demonstrate a Plurality criterion failure.
	// The example is by Kevin Venzke.

	std::vector<std::string> election = {
		"29: A",
		"28: B > C",
		"23: C",
		"20: D > C"
	};

	std::string desired_outcome = "B > D = C = A";

	std::shared_ptr<top_vote_path> tvp = std::make_shared<top_vote_path>();

	EXPECT_EQ(
		interpret_ballots_get_social_ordering(tvp,
			election),
		desired_outcome);
}

TEST(TopVotePath, ShortcuttingNotInvariantSix) {
	// Tests against "shortcutting", which may otherwise cause
	// monotonicity failures.

	// "Shortcutting" means assuming that when there is already a
	// path from A to B, there is no need to descend down other
	// paths that pass from A through B. This is wrong.

	std::vector<std::string> election = {
		"1: A > E > F > D > C > B",
		"1: B > A > D > C > E > F",
		"1: B > E > F > A > C > D",
		"1: C > F > B > A > E > D",
		"1: D > A > B > C > E > F",
		"1: D > E > B > A > F > C",
		"1: E > D > F > A > B > C"
	};

	std::string desired_outcome = "B > D > F = E = C = A";

	std::shared_ptr<top_vote_path> tvp = std::make_shared<top_vote_path>();

	EXPECT_EQ(
		interpret_ballots_get_social_ordering(tvp,
			election),
		desired_outcome);
}

TEST(TopVotePath, ShortcuttingNotInvariantFive) {
	// Five-candidate shortcutting test.

	std::vector<std::string> election = {
		"1: A > C > B > E > D",
		"1: A > D > C > E > B",
		"1: B > D > C > A > E",
		"1: B > D > E > A > C",
		"1: B > E > A > D > C",
		"1: B > E > C > A > D",
		"1: C > A > B > D > E",
		"1: C > D > E > A > B",
		"1: C > E > D > A > B",
		"1: D > B > E > A > C",
		"1: E > A > C > B > D"
	};

	std::string desired_outcome = "B > C > E = D = A";

	std::shared_ptr<top_vote_path> tvp = std::make_shared<top_vote_path>();

	EXPECT_EQ(
		interpret_ballots_get_social_ordering(tvp,
			election),
		desired_outcome);
}