#!/bin/bash

set -e

make -C /lib/modules/$(uname -r)/build/ M=$(pwd) modules

