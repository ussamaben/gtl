#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif

typedef struct s_list
{
	char			*content;
	struct s_list	*next;
}	t_list;

/* nsakh len caracteres f blasa jdida */
char	*copy_chunk(char *src, int len)
{
	char	*copy;
	int		i;

	copy = malloc(len + 1);
	if (!copy)
		return (NULL);
	i = 0;
	while (i < len)
	{
		copy[i] = src[i];
		i++;
	}
	copy[i] = '\0';
	return (copy);
}

/* zid node f lakhir (1 = nja7, 0 = malloc fshel) */
int	add_node(t_list **head, char *chunk)
{
	t_list	*new;
	t_list	*last;

	new = malloc(sizeof(t_list));
	if (!new)
		return (0);
	new->content = chunk;
	new->next = NULL;
	if (!*head)
	{
		*head = new;
		return (1);
	}
	last = *head;
	while (last->next)
		last = last->next;
	last->next = new;
	return (1);
}

/* wach kayn \n f liste? */
int	list_has_nl(t_list *head)
{
	int	i;

	while (head)
	{
		i = 0;
		while (head->content[i])
		{
			if (head->content[i] == '\n')
				return (1);
			i++;
		}
		head = head->next;
	}
	return (0);
}

/* tool d la ligne (m3a \n) */
int	line_len(t_list *head)
{
	int	len;
	int	i;

	len = 0;
	while (head)
	{
		i = 0;
		while (head->content[i])
		{
			len++;
			if (head->content[i] == '\n')
				return (len);
			i++;
		}
		head = head->next;
	}
	return (len);
}

/* bni la ligne men les nodes */
char	*build_line(t_list *head)
{
	char	*line;
	int		len;
	int		i;
	int		j;

	len = line_len(head);
	if (len == 0)
		return (NULL);
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (head && i < len)
	{
		j = 0;
		while (head->content[j] && i < len)
			line[i++] = head->content[j++];
		head = head->next;
	}
	line[i] = '\0';
	return (line);
}

/* free kolchi */
void	free_list(t_list *head)
{
	t_list	*tmp;

	while (head)
	{
		tmp = head->next;
		free(head->content);
		free(head);
		head = tmp;
	}
}

/* n7ft ghir l'reste li mor \n */
void	clean_list(t_list **head)
{
	t_list	*last;
	char	*rest;
	int		i;
	int		j;

	last = *head;
	while (last->next)
		last = last->next;
	i = 0;
	while (last->content[i] && last->content[i] != '\n')
		i++;
	rest = NULL;
	if (last->content[i] == '\n' && last->content[i + 1])
	{
		j = i + 1;
		while (last->content[j])
			j++;
		rest = copy_chunk(last->content + i + 1, j - i - 1);
	}
	free_list(*head);
	*head = NULL;
	if (rest && !add_node(head, rest))
		free(rest);
}

/* nqra 7ta nl9a \n wla EOF (0 = erreur) */
int	read_to_list(int fd, t_list **head)
{
	char	*buff;
	char	*chunk;
	int		ret;

	buff = malloc(BUFFER_SIZE + 1);
	if (!buff)
		return (0);
	while (!list_has_nl(*head))
	{
		ret = read(fd, buff, BUFFER_SIZE);
		if (ret < 0)
			return (free(buff), 0);
		if (ret == 0)
			break ;
		buff[ret] = '\0';
		chunk = copy_chunk(buff, ret);
		if (!chunk || !add_node(head, chunk))
			return (free(chunk), free(buff), 0);
	}
	free(buff);
	return (1);
}

char	*get_next_line(int fd)
{
	static t_list	*head;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
	{
		free_list(head);
		head = NULL;
		return (NULL);
	}
	if (!read_to_list(fd, &head))
	{
		free_list(head);
		head = NULL;
		return (NULL);
	}
	line = build_line(head);
	if (!line)
	{
		free_list(head);
		head = NULL;
		return (NULL);
	}
	clean_list(&head);
	return (line);
}

/* ---------- main d'essai (7iydo mnin tssali) ---------- */
int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	if (fd == -1)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("[%s]\n", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
