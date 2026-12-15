<?php

// $_POST['recipient']

if (!isset($_POST['recipient']) || !is_string($_POST['recipient'])) {
  json_failure('badrecipient', "Invalid recipient");
  return true;
}

require_once('inc/messages.inc');

purge_stale_messages();

$messages = array();
foreach (retrieve_messages($_POST['recipient']) as $msg) {
  $messages[] = json_decode($msg);
}

json_out('messages', $messages);

json_success();
