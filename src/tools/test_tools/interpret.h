// Test helpers for getting outcomes based on interpreted
// ballots.

#include "multiwinner/methods/methods.h"
#include "singlewinner/method.h"

#include "interpreter/rank_order.h"
#include "tools/tools.h"

std::string interpret_ballots_get_social_ordering(
	const std::shared_ptr<election_method> & method,
	const std::vector<std::string> & ballots) {

	rank_order_int interpreter;
	ordering_tools otools;

	// Returns a pair: the first is a map from candidate
	// names to integers, and the second is an election (ballot set).

	names_and_election interpreted_election =
		interpreter.interpret_ballots(ballots, false);

	size_t num_candidates = interpreted_election.first.size();

	ordering outcome = method->elect(
			interpreted_election.second, num_candidates);

	std::string outcome_text = otools.ordering_to_text(
			outcome, false);

	return outcome_text;
}

/* TODO
But I need a proportional ordering class, and then one might start to wonder,
"how's that different from just 'election method'"? Well, it isn't because
they both return orderings, and it is, because election method is used for
single-winner methods... so I need to figure out how to clear that overloading
up.

std::vector<std::string> interpret_ballots_get_outcome(
	const SchulzePropOrdering * method, size_t num_seats,
	const std::vector<std::string> & ballots) {

	rank_order_int interpreter;

	// Returns a pair: the first is a map from candidate
	// names to integers, and the second is an election (ballot set).

	names_and_election interpreted_election =
		interpreter.interpret_ballots(ballots, false);

	size_t num_candidates = interpreted_election.first.size();

	council_t outcome = method->get_ordered_council(
			interpreted_election.second, num_candidates);

	std::vector<std::string> winners;

	for (auto i: outcome) {
		winners.push_back(interpreted_election.first[i]);
	}

	return winners;
}

*/