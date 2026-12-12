<?php

require_once('inc/playlist.inc');
require_once('inc/racing-state.inc');

$playlist_entry = first_playlist_entry();
if (!$playlist_entry) {
  // Without this check, an empty (or completed) playlist crashed with a SQL
  // error trying to make a round for a null class.
  json_failure('no-playlist', "There are no unfinished rounds in the playlist.");
} else {
  activate_playlist_entry($playlist_entry);
  set_racing_state(1);

  json_success();
}

?>