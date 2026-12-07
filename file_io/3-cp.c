
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

/**
 * close_checked - Closes a file descriptor
 * @fd: File descriptor to close
 */
static void close_checked(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * copy_data - Copies data from one file to another
 * @fd_from: Source file descriptor
 * @fd_to: Destination file descriptor
 * @file_from: Source file name
 * @file_to: Destination file name
 */
static void copy_data(int fd_from, int fd_to,
		      const char *file_from, const char *file_to)
{
	char buffer[1024];
	ssize_t bytes_read, bytes_written;
	size_t total;

	while ((bytes_read = read(fd_from, buffer, 1024)) > 0)
	{
		total = 0;
		while (total < (size_t)bytes_read)
		{
			bytes_written = write(fd_to, buffer + total,
					      bytes_read - total);
			if (bytes_written <= 0)
			{
				close_checked(fd_from);
				close_checked(fd_to);
				dprintf(STDERR_FILENO, "Error: Can't write to %s\n",
					file_to);
				exit(99);
			}
			total += bytes_written;
		}
	}
	if (bytes_read == -1)
	{
		close_checked(fd_from);
		close_checked(fd_to);
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n",
			file_from);
		exit(98);
	}
	close_checked(fd_from);
	close_checked(fd_to);
}

/**
 * main - Copies the content of a file to another file
 * @argc: Number of arguments
 * @argv: Arguments
 *
 * Return: 0 on success
 */
int main(int argc, char *argv[])
{
	int fd_from, fd_to;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}
	fd_from = open(argv[1], O_RDONLY);
	if (fd_from == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", argv[1]);
		exit(98);
	}
	fd_to = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (fd_to == -1)
	{
		close_checked(fd_from);
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
		exit(99);
	}
	copy_data(fd_from, fd_to, argv[1], argv[2]);
	return (0);
}
