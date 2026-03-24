FROM gcc:latest
WORKDIR /app
RUN apt-get update && apt-get install -y wget
RUN wget https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h
COPY main.cpp .
RUN g++ -O2 main.cpp -o app -pthread


CMD ["./app"]