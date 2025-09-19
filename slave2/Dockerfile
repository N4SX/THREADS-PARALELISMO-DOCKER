FROM gcc:latest
WORKDIR /app
COPY . .
RUN g++ -std=c++17 -o slave2_app slave2.cpp -lpthread
CMD ["./slave2_app"]