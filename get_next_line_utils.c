/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chrilomb <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 15:12:17 by chrilomb          #+#    #+#             */
/*   Updated: 2025/12/17 16:46:29 by chrilomb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

t_size	ft_strlen(char *str)
{
	t_size	i;

	i = 0;
	while (str && str[i])
		i++;
	return (i);
}

char	*ft_substr(char *s, unsigned int start, t_size len)
{
	char	*sub_string;
	t_size	j;
	t_size	i;

	i = 0;
	j = 0;
	if (start >= ft_strlen(s))
		return (NULL);
	if (len > ft_strlen(s + start))
		len = ft_strlen(s + start);
	sub_string = (char *)malloc(len + 1 * sizeof(char));
	if (!sub_string)
		return (NULL);
	while (s[i])
	{
		if (i >= start && j < len)
		{
			sub_string[j] = s[i];
			j++;
		}
		i++;
	}
	sub_string[len] = '\0';
	return (sub_string);
}

t_gnl	init_gnl(int t)
{
	t_line	ls;
	t_gnl	ret;
	
	if (t == 1)
	{
		ret.bytes_read = 0;
		ret.ftime = 2;
		ret.ret_ct = 0;
		ls.app_line = NULL;
		ls.next = NULL;
		ret.ptr = &ls;
		ret.lst = &ls;
		return (ret);
	}
}
