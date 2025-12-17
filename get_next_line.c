/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chrilomb <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 14:43:51 by chrilomb          #+#    #+#             */
/*   Updated: 2025/12/17 16:45:35 by chrilomb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "get_next_line.h"

static int	check_nl(t_gnl *gnl)
{
	gnl->ct = 0;
	while (gnl->buf[gnl->ct] != 0 && gnl->buf[gnl->ct] != '\n')
		gnl->ct++;
	if (gnl->ct != gnl->bytes_read)
		return (TRUE);
	return (FALSE);
}

char	*ft_flstrjoin(t_gnl *gnl, char *ptr)
{
	int	i;

	gnl->ret_len = ft_strlen(ptr);
	while (gnl->lst)
	{
		gnl->ret_len += ft_strlen(gnl->lst->app_line);
		gnl->lst = gnl->lst->next;
	}
	gnl->line_ret = (char *)malloc((gnl->ret_len + 1) * sizeof(char));
	if (!gnl->line_ret)
		return (free(ptr), NULL);
	gnl->lst = gnl->ptr;
	while (gnl->lst)
	{
		i = 0;
		while (gnl->lst->app_line[i])
			gnl->line_ret[gnl->ret_ct + i] = gnl->lst->app_line[i++];
		gnl->ret_ct += i;
		gnl->lst = gnl->lst->next;
	}
	while (*ptr)
		gnl->line_ret[gnl->ret_ct++] = *ptr++;
	gnl->line_ret[gnl->ret_ct++] = *ptr++;
	return (free(ptr), gnl->line_ret);
}

static char	*append_return(t_gnl *gnl)
{
	char	*ret;

	ret = ft_substr(gnl->buf, 0, gnl->ct + 2);
	if (!ret)
		return (NULL);
	if (gnl->lst->app_line)
		ret = ft_flstrjoin(gnl, ret);
	gnl->lst->app_line = ft_substr(gnl->buf, gnl->ct + 2, ft_strlen(gnl->buf));
	if (!gnl->lst->app_line)
		return (free(ret), NULL);
}

char	*get_next_line(int fd)
{
	static t_gnl	gnl = (t_gnl){0};

	if (gnl.ftime == 0)
		gnl = init_gnl(1);
	if (BUFFER_SIZE < 0 || (fd < 0 && fd > MAX_FD))
		return (NULL);
	while (gnl.bytes_read > 0)
	{
		gnl.bytes_read = read(fd, &(gnl.buf), BUFFER_SIZE);
		gnl.buf[gnl.bytes_read] = 0;
		if (check_nl(&gnl) == TRUE)
			return (append_return(&gnl));
		else
			append_to_save(gnl);
	}
}
int main()
{
	int fd = open("log", O_RDONLY);
	char	*line = "meow";
	while (line)
	{
		line = get_next_line(fd);
		printf("my line does : %s\n", line);
		free(line);
	}
}
