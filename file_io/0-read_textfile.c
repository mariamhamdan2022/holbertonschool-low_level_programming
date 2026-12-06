#include "main.h"
#include <fcntl.h>
#include <unistd.h>

/**
 * read_textfile - reads a text file and prints it to POSIX stdout
 * @filename: name of the file to read
 * @letters: number of letters to read and print
 *
 * Return: actual number of letters printed, or 0 on failure
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	int fd;
	ssize_t r, w, total = 0;
	size_t to_read;
	char buffer[1024];

	if (filename == NULL)
		return (0);

	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (0);

	while ((size_t)total < letters)
	{
		to_read = letters - (size_t)total;
		if (to_read > sizeof(buffer))
			to_read = sizeof(buffer);

		r = read(fd, buffer, to_read);
		if (r == -1)
		{
			close(fd);
			return (0);
		}
		if (r == 0)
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
	return (total);
}
