<?php

// Without SET_UP permission, only these settings may be read.  (In particular,
// the database connection string and server directory paths are not exposed.)
$public_settings = array('balloting');
$can_see_all = have_permission(SET_UP_PERMISSION);

if (!$can_see_all && !isset($_GET['key'])) {
  json_not_authorized();
  // Returning true tells action.php that the query was recognized.
  return true;
}

$settings = $can_see_all ? array('db-connection' => $db_connection_string) : array();

if (isset($_GET['key'])) {
  $stmt = $db->prepare('SELECT itemvalue FROM RaceInfo WHERE itemkey = :key');
  foreach (explode(',', $_GET['key']) as $key) {
    if (!$can_see_all && !in_array($key, $public_settings, /*strict*/true)) {
      continue;
    }
    $stmt->execute(array(':key' => $key));
    $settings[$key] = $stmt->fetch(PDO::FETCH_NUM)[0];
  }
} else {
  $stmt = $db->prepare('SELECT itemkey, itemvalue FROM RaceInfo');
  $stmt->execute(array());
  foreach ($stmt as $row) {
    $settings[$row['itemkey']] = $row['itemvalue'];
  }
}

json_out('settings', $settings);

?>
