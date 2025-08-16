#!/bin/bash
# shortcut cmd to remove most recent container

dname=$(docker container list --all | grep playpack | awk '{print $1}' | head -n1)
docker container rm $dname
