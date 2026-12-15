<?php

// $_POST['message']: an object (form-encoded as message[field]=...), with an
// optional 'recipient' field.
//
// No permission check: this carries WebRTC signaling between the remote camera
// page (camera.php) and replay page (replay.php), which run without logging in.
// Inputs are bounded instead so the message queue can't be used as a dumping
// ground.

require_once('inc/messages.inc');

// Recipient column is VARCHAR(50); WebRTC offers/answers are a few KB.
define('MAX_MESSAGE_RECIPIENT_LENGTH', 50);
define('MAX_MESSAGE_LENGTH', 64 * 1024);

function message_recipient_ok($recipient) {
  return is_string($recipient) && strlen($recipient) <= MAX_MESSAGE_RECIPIENT_LENGTH;
}

if (!isset($_POST['message'])) {
  json_failure('nomessage', "No message provided");
  return true;
}
$msg = $_POST['message'];

if (isset($_POST['recipient'])) {
  // This form isn't currently used
  $recipient = $_POST['recipient'];
  $body = $msg;
} else if (is_array($msg)) {
  $recipient = isset($msg['recipient']) ? $msg['recipient'] : "";
  $body = json_encode($msg);
} else {
  json_failure('badmessage', "Message must be an object");
  return true;
}

if (!message_recipient_ok($recipient)) {
  json_failure('badrecipient', "Invalid recipient");
  return true;
}
if (!is_string($body) || strlen($body) > MAX_MESSAGE_LENGTH) {
  json_failure('toolarge', "Message too large");
  return true;
}

send_message($recipient, $body);

purge_stale_messages();

json_success();

?>
