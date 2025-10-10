/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fprintf.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 20:00:11 by helin             #+#    #+#             */
/*   Updated: 2025/10/10 13:42:44 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdarg.h>

/*
** @brief      Handles the format specifier after a '%' character.
** @param      fd      The file descriptor to write to.
** @param      args    The va_list containing the arguments.
** @param      format  The character representing the format specifier (e.g.,
	's', 'd').
*/
static void	ft_format_handler(int fd, va_list args, const char format)
{
	if (format == 's')
		ft_putstr_fd(va_arg(args, char *), fd);
	else if (format == 'd')
		ft_putnbr_fd(va_arg(args, int), fd);
	else if (format == 'c')
		ft_putchar_fd(va_arg(args, int), fd);
}

/*
** @brief      The main ft_fprintf function.
** @param      fd      The file descriptor to write to.
** @param      format  The format string.
** @param      ...     The variable arguments.
*/
void	ft_fprintf(int fd, const char *format, ...)
{
	va_list	args;
	int		i;

	va_start(args, format);
	i = 0;
	while (format[i])
	{
		if (format[i] == '%')
		{
			ft_format_handler(fd, args, format[i + 1]);
			i++;
		}
		else
		{
			write(fd, &format[i], 1);
		}
		i++;
	}
	va_end(args);
}
