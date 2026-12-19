# syntax=docker/dockerfile:1

# --------------------------------------------------------------------
# The GUCEF development image, also the job image of the CI (infra/k3s/forgejo/runner/setup.sh): node:20-bookworm
# (buildpack-deps:bookworm with Node.js 20, which the CI actions run on) plus the compilers and tools to build, test,
# package and debug GUCEF. The Debian release is the one the CI packages are built for.
# --------------------------------------------------------------------

ARG BASE_IMAGE=node:20-bookworm
FROM ${BASE_IMAGE}
RUN apt-get update \
 && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
        apt-utils build-essential git-all clang clang-tools clang-tidy llvm cppcheck libssl-dev rpm libx11-dev \
        libx11-xcb-dev libxrandr-dev libxcb-randr0-dev libwayland-dev \
        libegl-dev libgl-dev libglu1-mesa-dev libgles-dev graphviz doxygen cmake ninja-build ccache patchelf dpkg-dev python3 \
        python3-venv ssh gdb gdbserver openssh-server netcat-traditional supervisor vim grep rsync gh \
 && rm -rf /var/lib/apt/lists/*

# Expose the port for gdbserver
EXPOSE 4020

# Add the script which will init the repo as needed on startup
COPY ./repo_setup.sh /repo_setup.sh
RUN chmod +x /repo_setup.sh

# --------------------------------------------------------------------
# For broad compatibility and access we will use a dedicated SSH server inside 
# the container
# --------------------------------------------------------------------

# Switch to root to perform file operations
USER root

RUN mkdir -p /var/run/sshd

# Set root password for SSH access (change 'admin' to your desired password)
RUN echo 'root:admin' | chpasswd

# Enable root login via SSH and password authentication
# which means allowing the "root" user to log in using a password instead of relying on other authentication methods like SSH keys.
# Ensure the SSH configuration is set correctly
RUN echo "PermitRootLogin yes" >> /etc/ssh/sshd_config
RUN echo "PasswordAuthentication yes" >> /etc/ssh/sshd_config

# Modify PAM configuration to prevent issues with systemd
RUN sed 's@session\s*required\s*pam_loginuid.so@session optional pam_loginuid.so@g' -i /etc/pam.d/sshd

# modifies the Pluggable Authentication Module configuration for the SSH daemon to prevent possible issues with systemd.
RUN sed 's@session\s*required\s*pam_loginuid.so@session optional pam_loginuid.so@g' -i /etc/pam.d/sshd
# exposes port 22 in the container, allowing SSH connections to the SSH server running inside the container.
EXPOSE 22
# Add a script to check if the SSH port is open and report back
COPY check_ssh_port.sh /check_ssh_port.sh
RUN chmod +x /check_ssh_port.sh

# --------------------------------------------------------------------
# We want to be able to test and run multiple applications inside the 
# container since its a dev environment. We use supervisor to do that.
# --------------------------------------------------------------------

# Create supervisord configuration directory
RUN mkdir -p /etc/supervisor/conf.d

# Copy supervisord configuration file
COPY ./supervisord.conf /etc/supervisor/conf.d/supervisord.conf

# --------------------------------------------------------------------
# Add this custom entry point to allow to control startup in a script to
# add more custom actions as needed.
# --------------------------------------------------------------------

# Add a script to start both the SSH server and the agent application 
COPY github_gucef_dev_base_entrypoint.sh /github_gucef_dev_base_entrypoint.sh 
RUN chmod +x /github_gucef_dev_base_entrypoint.sh

# Set the entrypoint to the start script we installed above
ENTRYPOINT ["/github_gucef_dev_base_entrypoint.sh"]
