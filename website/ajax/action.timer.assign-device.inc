<?php

if (!have_permission(SET_UP_PERMISSION)) {
  json_not_authorized();
  // Returning true tells action.php that the action was recognized.
  return true;
}

// $_POST['device'], empty for no choice

try {
  execute_once('INSERT INTO TimerSettings(kind, pending)'
               .' VALUES(:kind, :value)',
               array(':kind' => 'pending-device',
                     ':value' => $_POST['device']));
} catch (PDOException $p) {
}

json_success();
?>
