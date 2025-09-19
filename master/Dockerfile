FROM gcc:latest
WORKDIR /app
COPY . .
RUN g++ -std=c++17 -o master_app master.cpp -lpthread
CMD ["./master_app"]