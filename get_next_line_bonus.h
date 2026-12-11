/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aherradi <aherradi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 09:55:58 by aherradi          #+#    #+#             */
/*   Updated: 2026/12/07 09:56:01 by aherradi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
# define SPLIT '\n'
# define NOT_FOUND -1
# define MAX_OPEN 1024

typedef struct s_var
{
	char	*buf;
	char	*temp;
	int		is_found;
	int		n;
}	t_var;

char	*get_next_line(int fd);
char	*ft_strdup(char *str);
char	*ft_strjoin(char **static_buf, char *s2);
char	*ft_substr(char *s, int start, int len);
char	*ft_result(char **static_buf, int index);
int		ft_strchr(char *s, char c);
int		ft_strlen(char *s);

#endif
