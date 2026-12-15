<?php

require_once('inc/authorize.inc');

// Passwords written by write_config_roles_file() in inc/write-config-files.inc,
// and published in the "Default Roles and Passwords" document.  Anyone who has
// read the documentation knows them.
function shipped_default_passwords() {
  return array('flashbulb', 'murphy', 'doyourbest');
}

// Returns the names of roles whose password is one of the shipped defaults.
function roles_with_default_passwords() {
  global $roles;
  $defaults = shipped_default_passwords();
  $result = array();
  if (!isset($roles) || !is_array($roles)) {
    return $result;
  }
  foreach ($roles as $name => $role) {
    if ($name !== '' && isset($role['password']) &&
        in_array((string) $role['password'], $defaults, true)) {
      $result[] = $name;
    }
  }
  return $result;
}

// Emits a warning box for users who can change set-up, if any role still uses a
// shipped default password.
function warn_about_default_passwords() {
  if (!have_permission(SET_UP_PERMISSION)) {
    return;
  }
  $names = roles_with_default_passwords();
  if (empty($names)) {
    return;
  }
  $configdir = isset($_SERVER['DERBYNET_CONFIG_DIR']) ? $_SERVER['DERBYNET_CONFIG_DIR'] : 'local';
  echo "<div class=\"default-password-warning\""
      ." style=\"margin: 8px auto; max-width: 900px; padding: 8px 12px;"
      ." border: 2px solid #c00; background: #fee; color: #600; font-weight: bold;\">\n";
  echo "The following role".(count($names) == 1 ? " still uses its" : "s still use their")
      ." default password: ".htmlspecialchars(implode(', ', $names), ENT_QUOTES, 'UTF-8').".";
  echo " Anyone on your network who knows the defaults can log in."
      ." Change the passwords in "
      .htmlspecialchars($configdir.DIRECTORY_SEPARATOR.'config-roles.inc', ENT_QUOTES, 'UTF-8')
      ." on the server.\n";
  echo "</div>\n";
}

?>
