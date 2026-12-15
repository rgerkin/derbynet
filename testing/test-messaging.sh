#! /bin/bash

BASE_URL=$1
set -e -E -o pipefail
source `dirname $0`/common.sh

RESET_SOURCE=messaging `dirname $0`/reset-database.sh "$BASE_URL"
curl_postj action.php "action=database.execute&script=drop-message-queue-table" | check_jsuccess

# This is the weird application/x-www-form-urlencoded encoding for:
# message={"recipient": "AA", "key": "first-value"}
curl_postj action.php "action=message.send&message%5Brecipient%5D=AA&message%5Bkey%5D=first-value" | check_jsuccess
curl_postj action.php "action=message.retrieve&recipient=BB" | \
    jq '.messages | length' | expect_eq 0
curl_postj action.php "action=message.retrieve&recipient=AA" | \
    jq '.messages | length == 1 and .[0].key == "first-value"' | expect_eq true
curl_postj action.php "action=message.retrieve&recipient=AA" | \
    jq '.messages | length' | expect_eq 0

# Malformed or oversized messages are refused
curl_postj action.php "action=message.send&message=not-an-object" | check_jfailure badmessage
curl_postj action.php "action=message.send&message%5Brecipient%5D=$(printf 'x%.0s' $(seq 1 60))&message%5Bkey%5D=v" \
    | check_jfailure badrecipient
curl_postj action.php "action=message.send&message%5Brecipient%5D=AA&message%5Bkey%5D=$(head -c 70000 /dev/zero | tr '\0' 'x')" \
    | check_jfailure toolarge
curl_postj action.php "action=message.retrieve" | check_jfailure badrecipient
curl_postj action.php "action=message.retrieve&recipient=AA" | \
    jq '.messages | length' | expect_eq 0

# Replay status must be one of the documented codes
curl_postj action.php "action=replay.message&status=%3Cscript%3E&finished-replay=0" | check_jfailure badstatus
curl_postj action.php "action=replay.message&status=99&finished-replay=0" | check_jfailure badstatus
curl_postj action.php "action=replay.message&status=-4&finished-replay=0" | check_jsuccess
