// This is a helper (not really a method) intended to pick every council
// that passes Droop proportionality criteria. It also provides a function
// that determines if a given council passes the DPC.

#include "coalitions/coalitions.h"
#include "method.h"

class quota_helper : public exhaustive_method {
	private:
		void add_method_scores(const combo::it & start,
			const combo::it & end,
			score_aggregate & positive_valid);

		std::vector<coalition_data> solid_coalitions;
		size_t council_size;

	public:

		bool is_droop_proportional(const combo::it & council_start,
			const combo::it & council_end) const;

		void process_ballots(const election_t & ballots,
			size_t num_candidates) {

			solid_coalitions = get_solid_coalitions(
					ballots, std::vector<bool>(num_candidates, true),
					num_candidates);
		}

		quota_helper(size_t council_size_in) {
			council_size = council_size_in;
		}

		// Required due to the way the exhaustive method runner works.
		// Don't use this; it will throw an error.
		quota_helper() {
			council_size = 0;
		}

		std::string name() const {
			return "Droop Quota Helper";
		}
};