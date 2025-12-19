#include <iostream>
#include <sstream>
#include <exception>
#include <sys/socket.h>
#include <sys/types.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>


void	print_green( void ) {
	std::cout << "\e[32m";
}

void    print_red( void ) {
        std::cout << "\e[31m";
}

void	reset( void ) {
	std::cout << "\e[0m" << std::endl;
}

class	Server{
	private:
		int	port;
		int	fd;
	public:
		~Server(){};

		void	init(){
			this->fd = socket(AF_INET, SOCK_STREAM, 0);
			//SOL_SOCKET -> generaliza os protocolos que poderao ser usados
			//SO_REUSEADDR -> permite reutilizar portas mesmo que o server caia
			//SO_KEEPALIVE - > identifica clientes desconectados silenciosamente
			int	n = 0;
			setsockopt(this->fd, SOL_SOCKET, SO_REUSEADDR, &n, sizeof(n));
			//O_NONBLOCK -> para que o servidor não bloqueie pra apenas 1 cliente
			//F_SETFL -> para dizer que queremos alterar as flags
			fcntl(this->fd/*int*/, F_SETFL, O_NONBLOCK);
			//
			struct	sockaddr_in	s_add;
			s_add.sin_family = AF_INET; // ipv4
			s_add.sin_addr.s_addr = INADDR_ANY; // qualquer endereco a partir de localhost
			bind(this->fd, (struct sockaddr* )&s_add, sizeof(s_add));
			listen(this->fd, 3000);//SOMAXCOON);
		};

		void	setPort(int port){ this->port = port; };
		int	getPort( void ){ return this->port; }
};

int	main(int ac, char **av){
	//print_green();	
	std::cout << "* *** **** EDMILSON IRC **** *** *" << std::endl;
	reset();

	if (ac != 3) {
		print_red();
		std::cout << "Connection lost: you must set all paramns";
		reset();
		return 1;
	}
	try {
		Server	irc;
	
		std::stringstream	in(av[2]);
		int			port = 0;

		in >> port;
		irc.setPort(port);
		irc.init();
		//std::cout << irc.getPort() << std::endl;
	} catch (std::exception &e) {
		std::cout << e.what() << std::endl;
	}
}
