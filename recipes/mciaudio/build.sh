#!/bin/sh
set -eu
SAORI_PRODUCT=mciaudio exec sh "$(dirname "$0")/../saori/build.sh" "$@"
