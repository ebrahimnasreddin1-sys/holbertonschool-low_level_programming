#include "main.h"
#include <fcntl.h>
#include <unistd.h>

/**
 * create_file - creates a file and writes text content
 * @filename: name of the file
 * @text_content: content to write
 * Return: 1 on success, -1 on failure
 */
int create_file(const char *filename, char *text_content)
{
	int fd;
	size_t len = 0, written = 0;
	ssize_t w;

	if (filename == NULL)
		return (-1);

	if (text_content != NULL)
	{
		while (text_content[len] != '\0')
			len++;
	}

	fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0600);
	if (fd == -1)
		return (-1);

	while (written < len)
	{
		w = write(fd, text_content + written, len - written);
		if (w <= 0)
		{
			close(fd);
			return (-1);
		}
		written += w;
	}

	if (close(fd) == -1)
		return (-1);

	return (1);
}
