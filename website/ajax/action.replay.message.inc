<?php
// $_POST['status']
// $_POST['finished-replay'] (0/1)
// No permission check: the replay page (replay.php) runs on an unattended
// machine without logging in.  Inputs are validated instead.

require_once('inc/replay.inc');

function not_empty_string($s) {
  return $s !== "";
}

$replay = get_replay();

if ($replay['state'] != REPLAY_CONNECTED) {
  write_raceinfo('replay_state', REPLAY_CONNECTED);
}

// Status codes are small integers; see $status_array in inc/replay.inc.
$status = isset($_POST['status']) ? $_POST['status'] : 0;
if (!is_numeric($status) || intval($status) < -4 || intval($status) > 2) {
  json_failure('badstatus', "Unrecognized replay status");
  return true;
}
write_raceinfo('replay_reported', intval($status));
write_raceinfo('replay_last_contact', time());

$queue = drain_queue();
if ($replay['state'] != REPLAY_CONNECTED) {
  array_unshift($queue, 'HELLO');
}
json_out('replay', $queue);

json_success();
?>
