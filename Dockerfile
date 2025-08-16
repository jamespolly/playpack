# syntax=docker/dockerfile:1
FROM ubuntu:22.04

WORKDIR /usr/src

# install dependencies
RUN apt-get update && apt-get install -y wget vim make gfortran lsb-release gnupg software-properties-common
RUN wget https://apt.llvm.org/llvm.sh && chmod +x llvm.sh && ./llvm.sh all
RUN apt-get install -y flang-19
RUN ln -s /usr/bin/clang-19 /usr/bin/clang && \
    ln -s /usr/bin/clang++-19 /usr/bin/clang++ && \
    ln -s /usr/bin/flang-new-19 /usr/bin/flang

RUN wget https://github.com/Reference-LAPACK/lapack/archive/refs/tags/v3.12.1.tar.gz && tar -xvf v3.12.1.tar.gz 
WORKDIR /usr/src/lapack-3.12.1/ 
RUN cp make.inc.example make.inc && make && cp *.a /usr/lib/.

RUN mkdir /usr/src/playpack
COPY test_lapack.cpp /usr/src/playpack/.
COPY matrix.txt /usr/src/playpack/.
COPY vector.txt /usr/src/playpack/.
COPY mtx_vec.h /usr/src/playpack/.
COPY io_math_txt.cpp /usr/src/playpack/.
WORKDIR /usr/src/playpack
RUN clang++ -o test_lapack test_lapack.cpp -L/usr/lib/lapack -llapack -lrefblas -lgfortran

ENTRYPOINT ["bash"]
