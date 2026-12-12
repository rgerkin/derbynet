<?php

if (isset($_POST['name'])) {
  $name = $_POST['name'];
  $password = isset($_POST['password']) ? $_POST['password'] : '';
  // Don't want the password parroted back in the response.
  $_POST['password'] = '...';
 } else {
  $name = '';
  $password = '';
}

$role = (is_string($name) && isset($roles[$name])) ? $roles[$name] : false;

if ($role) {
  // hash_equals for a constant-time, strict (non-type-juggling) comparison.
  if (is_string($password) && hash_equals((string) $role['password'], $password)) {
    // Issue a new session id on any change of privilege, to defeat session
    // fixation.
    if (session_status() == PHP_SESSION_ACTIVE && !headers_sent()) {
      session_regenerate_id(true);
    }
    $_SESSION['permissions'] = $role['permissions'];
    if (empty($name) && isset($_SESSION['setting_up'])) {
      unset($_SESSION['setting_up']);
    }      

    // Some clients are scripts running from RPi's or similar devices that may
    // not have an accurate clock.  The timecheck element allows the device to
    // be set reasonably close to the date.
    json_out('timecheck', date(DATE_ISO8601));

    if ($password) {
      $_SESSION['role'] = $name;
      json_out('role', $_SESSION['role']);
      json_success();
	} else {
      // Despite the unset, it appears $_SESSION['role'] will appear
      // as an empty string in subsequent accesses.
      unset($_SESSION['role']);
      json_success();
	}
  } else {
    json_failure('login', "Incorrect password");
  }
} else {
  json_failure('role', "No such role: ".(is_string($name) ? $name : ''));
}
?>