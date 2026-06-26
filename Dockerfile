FROM debian:trixie

ARG http_proxy
ARG https_proxy

RUN apt-get update && apt-get install -y \
    opam \
    build-essential \
    bubblewrap \
    git \
    m4 \
    pkg-config \
    cmake \
    graphviz \
    libcairo2-dev \
    libexpat1-dev \
    libgmp-dev \
    libgtk-3-dev \
    libgtksourceview-3.0-dev \
    python3-dev \
    python3-pyparsing \
    python3-tomli \
    zlib1g-dev \
    sudo \
    vim \
    emacs-nox \
    liblapack-dev libblas-dev gfortran \
    curl ca-certificates \
    screen autoconf automake libtool \
    python3.13-venv


ARG UID=1000
ARG GID=1000

RUN groupadd -g $GID developer && \
    useradd -m -u $UID -g $GID -s /bin/bash developer && \
    echo "developer ALL=(ALL) NOPASSWD:ALL" >> /etc/sudoers
USER developer

WORKDIR /home/developer

RUN opam init --disable-sandboxing -y --compiler 4.14.1

RUN echo 'eval $(opam env)' >> ~/.bashrc 
RUN echo 'export https_proxy=${https_proxy}' >> ~/.bashrc 
RUN echo 'export http_proxy=${http_proxy}' >> ~/.bashrc 
RUN echo 'export PATH="/home/developer/.opam/default/bin:$PATH"' >>  ~/.bashrc

RUN eval $(opam env)
RUN opam install -y why3=1.7.2 frama-c=30.0 alt-ergo=2.6.2 z3
RUN git clone https://github.com/cvc5/cvc5.git
RUN cd cvc5; ./configure.sh --auto-download; cd build; make; sudo make install 

RUN eval $(opam env); why3 config detect

WORKDIR /workspace
