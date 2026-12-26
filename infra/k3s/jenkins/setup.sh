#!/bin/bash

# print the current list of resources
kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml get services -n devops-tools
kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml get pvc -n devops-tools
kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml get pods -n devops-tools

# the image of the Jenkins server: from the image registry, else built and imported
source ../common/image-import.sh
output="$(./create_jenkins_server_image.sh)" || { echo "ERROR: the image of the Jenkins server was not made (above)." >&2; exit 1; }
printf '%s\n' "${output}"
JENKINS_IMAGE="$(tail -n 1 <<< "${output}")"
JENKINS_PULL_POLICY="$(image_pull_policy "${JENKINS_IMAGE}")"

# create a namespace to host Jenkins resources.
kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml create namespace devops-tools

kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml create configmap jenkins-casc --from-file=./jenkins_config.yaml -n devops-tools

kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml apply -f jenkins-volume.yaml -n devops-tools
kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml apply -f jenkins-serviceAccount.yaml -n devops-tools
kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml apply -f jenkins-service.yaml -n devops-tools
sed -e "s|\${JENKINS_IMAGE}|${JENKINS_IMAGE}|" -e "s|\${JENKINS_PULL_POLICY}|${JENKINS_PULL_POLICY}|" jenkins-deployment.yaml \
    | kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml apply -n devops-tools -f -

# extract the config from the pod so we can check it
#rm -f ./jenkins_config_from_pod.yaml
#./extract_jenkins_config.sh

# extract the admin password from the pod so we can check it
# note: when setting a admin password via config as we are this should not be needed and no such file would be generated
#rm -f ./initialAdminPassword
#./extract_initial_admin_password.sh

# print the list of resources again after the above
kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml get services -n devops-tools
kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml get pvc -n devops-tools
kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml get pods -n devops-tools

# First make the Jenkins CLI client available to our scripts
# This works with out custom image generated above which has the client jar staged inside the image
./copy_jenkins_client_cli_from_pod.sh

# Now generate the auto CI/CD user account
# We dont want to use the admin account for everything
./generate_cicd_user.sh
