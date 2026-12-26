#!/bin/bash

# the development image: from the image registry, else built and imported
output="$(./create_github_gucef_dev_base_image.sh)" || { echo "ERROR: the development image was not made (above)." >&2; exit 1; }
printf '%s\n' "${output}"

# deploy a container running the image we created above
DEV_BASE_IMAGE="$(tail -n 1 <<< "${output}")" ./deploy_github_gucef_dev_base.sh
