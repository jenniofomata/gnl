cat > ~/eval_main.c << 'EOF'
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(int ac, char **av)
{
	int		fd;
	char	*line;

	fd = 0;
	if (ac > 1)
		fd = open(av[1], O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("[%s]\n", line);
		free(line);
		line = get_next_line(fd);
	}
	printf("-> NULL\n");
	return (0);
}
EOF
