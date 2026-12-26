#!/bin/bash
# DEV_BASE_IMAGE: the image reference create_github_gucef_dev_base_image.sh prints (default: the imported image)
source ../common/image-import.sh
DEV_BASE_IMAGE="${DEV_BASE_IMAGE:-vanvelzen/github-gucef-dev-base:latest}"

sudo kubectl create namespace gucef

# Create the storage volume for the codebase
sudo kubectl apply -f ./code-volume.yaml -n gucef

# Deploy into k8s
sed -e "s|\${DEV_BASE_IMAGE}|${DEV_BASE_IMAGE}|" -e "s|\${DEV_BASE_PULL_POLICY}|$(image_pull_policy "${DEV_BASE_IMAGE}")|" deployment.yaml \
    | sudo kubectl apply -n gucef -f -

# Setup service for external convenient access into the dev space
sudo kubectl apply -f ./service.yaml -n gucef
sudo kubectl get services -n gucef


