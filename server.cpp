#include <boost/asio.hpp>
#include <ctime>
#include <iostream>
#include <string>

using boost::asio::ip::tcp;

std::string make_daytime_string() {
	std::time_t now = std::time(0);
	return std::ctime(&now);
}

int main() {	
	boost::asio::io_context io;
	
	tcp::acceptor acceptor(io, tcp::endpoint(tcp::v4(), 13));

	while(true) {
	tcp::socket socket(io);
	acceptor.accept(socket);

	std::string message = make_daytime_string();

	boost::system::error_code ignore_error;
	boost::asio::write(socket, boost::asio::buffer(message), ignore_error);


}
	return 0;
}
