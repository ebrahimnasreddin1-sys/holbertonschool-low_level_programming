#include "main.h"
#include <fcntl.h>
#include <unistd.h>

/**
 * read_textfile - reads a text file and prints it to standard output
 * @filename: name of the file
 * @letters: number of letters to read
 * Return: number of letters read and printed, or 0 on failure
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	int fd;
	ssize_t r, w;
	size_t total = 0;
	char buffer[1024];

	if (filename == NULL)
		return (0);

	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (0);

	while (total < letters)
	{
		r = read(fd, buffer, letters - total > 1024 ?
				1024 : letters - total);
		if (r <= 0)
			break;

		w = write(STDOUT_FILENO, buffer, r);
		if (w != r)
		{
			close(fd);
			return (0);
		}
		total += r;
	}

	close(fd);

	if (r == -1)
		return (0);

	return (total);
}
