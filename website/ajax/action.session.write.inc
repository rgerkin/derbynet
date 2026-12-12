<?php

// Persists a small number of UI preferences in the PHP session.  Only keys
// listed in $session_write_allowed may be written: in particular, this action
// must never be able to touch 'permissions', 'role', or 'setting_up', which
// would let any client grant itself arbitrary privileges.
//
// Each allowed key maps to the list of values it may take.
$session_write_allowed = array(
  'barcode-action' => array('locate', 'checkin', 'racer-photo', 'car-photo'),
);

$ok = true;
foreach ($_POST as $key => $val) {
  if (substr($key, 0, strlen("session_")) == "session_") {
    $session_key = substr($key, strlen("session_"));
    if (isset($session_write_allowed[$session_key]) &&
        in_array($val, $session_write_allowed[$session_key], /*strict*/true)) {
      $_SESSION[$session_key] = $val;
    } else {
      $ok = false;
    }
  }
}

if ($ok) {
  json_success();
} else {
  json_failure('notallowed', "Session key or value not allowed.");
}

?>
