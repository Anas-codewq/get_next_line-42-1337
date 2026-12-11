/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aherradi <aherradi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 20:26:29 by aherradi          #+#    #+#             */
/*   Updated: 2026/11/22 20:26:31 by aherradi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_result(char **static_buf, int index)
{
	char	*buf;
	char	*temp;

	buf = ft_substr(*static_buf, 0, index + 1);
	temp = ft_substr(*static_buf, index + 1,
			ft_strlen(*static_buf) - index - 1);
	free(*static_buf);
	*static_buf = temp;
	if (!buf || !*static_buf)
		return (free(*static_buf), *static_buf = NULL, free(buf), NULL);
	if ((*static_buf)[0] == '\0')
	{
		free(*static_buf);
		*static_buf = NULL;
	}
	return (buf);
}

void	check_and_alloc(t_var *var, int fd)
{
	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		var->buf = NULL;
		return ;
	}
	var->buf = malloc(((size_t)BUFFER_SIZE) + 1);
	var->n = 1;
	var->is_found = NOT_FOUND;
}

char	*get_next_line(int fd)
{
	static char	*static_buf;
	t_var		var;

	var.is_found = ft_strchr(static_buf, SPLIT);
	if (var.is_found >= 0 && static_buf)
		return (ft_result(&static_buf, var.is_found));
	check_and_alloc(&var, fd);
	if (!var.buf)
		return (free(static_buf), static_buf = NULL, NULL);
	while (var.n > 0 && var.is_found == NOT_FOUND)
	{
		var.n = read(fd, var.buf, BUFFER_SIZE);
		if (var.n > 0)
		{
			var.buf[var.n] = '\0';
			static_buf = ft_strjoin(&static_buf, var.buf);
			var.is_found = ft_strchr(static_buf, SPLIT);
		}
		if (!static_buf || var.n < 0)
			return (free(var.buf), free(static_buf), static_buf = NULL, NULL);
	}
	if (var.n == 0)
		return (var.temp = ft_strdup(static_buf), free(static_buf),
			static_buf = NULL, free(var.buf), var.temp);
	return (free(var.buf), ft_result(&static_buf, var.is_found));
}
