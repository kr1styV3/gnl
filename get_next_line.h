/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chrilomb <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 14:45:11 by chrilomb          #+#    #+#             */
/*   Updated: 2025/12/17 16:46:30 by chrilomb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE  65536
# endif

# include <fcntl.h>
# include <unistd.h>
# include <stdlib.h>

# define TRUE 0
# define FALSE 1
# define MAX_FD 1024

typedef unsigned long	t_size;

typedef struct s_line
{
	char			*app_line;
	struct s_line	*next;
}			t_line;

typedef struct s_gnl
{
	char			buf[BUFFER_SIZE];
	char			*line_ret;
	t_size			bytes_read;
	t_size			ct;
	t_size			ret_len;
	t_size			ret_ct;
	int			ftime;
	struct s_line	*ptr;
	struct s_line	*lst;
}		t_gnl;

t_gnl	init_gnl(void);
t_size	ft_strlen(char *str);
char	*get_next_line(int fd);
char	*ft_substr(char *s, unsigned int start, t_size len);

#endif //GET_NEXT_LINE_H
