
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

/**
 * close_file - closes a file descriptor
 * @fd: file descriptor
 */
void close_file(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * error_read - prints a read error and exits
 * @file: name of the source file
 */
void error_read(const char *file)
{
	dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", file);
	exit(98);
}

/**
 * error_write - prints a write error and exits
 * @file: name of the destination file
 */
void error_write(const char *file)
{
	dprintf(STDERR_FILENO, "Error: Can't write to %s\n", file);
	exit(99);
}

/**
 * copy_file - copies content from one file to another
 * @fd_from: source file descriptor
 * @fd_to: destination file descriptor
 * @file_from: source file name
 * @file_to: destination file name
 */
void copy_file(int fd_from, int fd_to,
	       const char *file_from, const char *file_to)
{
	char buffer[1024];
	ssize_t r, w, total;

	while ((r = read(fd_from, buffer, 1024)) > 0)
	{
		total = 0;
		while (total < r)
		{
			w = write(fd_to, buffer + total, r - total);
			if (w <= 0)
			{
				close_file(fd_from);
				close_file(fd_to);
				error_write(file_to);
			}
			total += w;
		}
	}
	if (r == -1)
	{
		close_file(fd_from);
		close_file(fd_to);
		error_read(file_from);
	}
}

/**
 * main - copies the content of one file to another
 * @argc: number of arguments
 * @argv: arguments
 * Return: 0 on success
 */
int main(int argc, char **argv)
{
	int fd_from, fd_to;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}
	fd_from = open(argv[1], O_RDONLY);
	if (fd_from == -1)
		error_read(argv[1]);
	fd_to = open(argv[2], O_CREAT | O_WRONLY | O_TRUNC, 0664);
	if (fd_to == -1)
	{
		close_file(fd_from);
		error_write(argv[2]);
	}
	copy_file(fd_from, fd_to, argv[1], argv[2]);
	close_file(fd_from);
	close_file(fd_to);
	return (0);
}
