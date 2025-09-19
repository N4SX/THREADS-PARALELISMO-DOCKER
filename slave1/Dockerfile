FROM gcc:latest
WORKDIR /app
COPY . .
RUN g++ -std=c++17 -o slave1_app slave1.cpp -lpthread
CMD ["./slave1_app"]