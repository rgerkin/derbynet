<?php
// Returns standings as computed by StandingsOracle: a map from standings key
// (e.g., 'st-r1' for roundid 1; see stkey_* in inc/standings.inc) to an array
// of places, each place being an array of racerids (more than one for a tie).
//
// Used by testing/test-reschedule.sh.

require_once('inc/standings.inc');

if (have_permission(VIEW_RACE_RESULTS_PERMISSION)) {
  $oracle = new StandingsOracle();
  json_out('standings', $oracle->all_standings);
  json_success();
} else {
  json_not_authorized();
}
?>
