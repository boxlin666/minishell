/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_exit_args.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 14:57:32 by helin             #+#    #+#             */
/*   Updated: 2025/11/05 15:00:58 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>

/**
 * @brief Assigns the final calculated value to the result pointer.
 *
 * This function correctly handles the sign and the special case of LONG_MIN.
 *
 * @param result    The final (long *) destination for the result.
 * @param res_val   The calculated unsigned long absolute value.
 * @param sign      The sign of the number (1 or -1).
 */
static void	assign_result(long *result, unsigned long res_val, int sign)
{
	if (sign == 1)
		*result = (long)res_val;
	else
	{
		if (res_val > (unsigned long)LONG_MAX)
			*result = LONG_MIN;
		else
			*result = (long)res_val * -1;
	}
}

/**
 * @brief Iterates through the string, parsing digits and checking for overflow.
 *
 * @param arg       The string of digits to parse.
 * @param res_val   A pointer to the unsigned long to store the result.
 * @param cutoff    The pre-calculated (LONG_MAX / 10).
 * @param cutlim    The pre-calculated (LONG_MAX % 10), adjusted for sign.
 * @return int      Returns 0 on overflow or invalid char, 1 on success.
 */
static int	process_digits(const char *arg, unsigned long *res_val,
				unsigned long cutoff, int cutlim)
{
	int	digit;

	while (*arg)
	{
		if (*arg < '0' || *arg > '9')
			return (0);
		digit = *arg - '0';
		if (*res_val > cutoff)
			return (0);
		if (*res_val == cutoff && (unsigned long)digit > (unsigned long)cutlim)
			return (0);
		*res_val = *res_val * 10 + (unsigned long)digit;
		arg++;
	}
	return (1);
}

/**
 * @brief Parses a digit string, manages overflow checks, and assigns the result.
 *
 * This function sets up the overflow boundaries (cutoff, cutlim) and
 * delegates the parsing loop and final assignment to helper functions.
 *
 * @param arg       The string to parse (must contain only digits).
 * @param sign      The sign of the number (1 or -1).
 * @param result    A pointer to a long to store the final value.
 * @return int      Returns 1 on success, 0 on failure (empty string,
 * invalid chars, or overflow).
 */
static int	parse_digits_and_check_overflow(const char *arg, int sign,
		long *result)
{
	unsigned long	res_val;
	unsigned long	cutoff;
	int				cutlim;

	res_val = 0;
	if (!*arg)
		return (0);
	cutoff = (unsigned long)LONG_MAX / 10;
	cutlim = (unsigned long)LONG_MAX % 10;
	if (sign == -1)
	{
		cutlim += 1;
	}
	if (!process_digits(arg, &res_val, cutoff, cutlim))
		return (0);
	assign_result(result, res_val, sign);
	return (1);
}

/**
 * @brief Checks if a string is a valid number (like atoi), with overflow
 * protection.
 *
 * @param arg       The string argument to check.
 * @param value     A pointer to a long where the result will be stored
 * if it is valid.
 * @return int      Returns 1 if the string is a valid long, 0 otherwise.
 */
int	is_valid_exit_arg(const char *arg, long *value)
{
	int		sign;
	long	result;

	sign = 1;
	result = 0;
	if (!arg || !*arg)
		return (0);
	if (*arg == '-' || *arg == '+')
	{
		if (*arg == '-')
			sign = -1;
		arg++;
	}
	if (!parse_digits_and_check_overflow(arg, sign, &result))
		return (0);
	if (value)
		*value = result;
	return (1);
}
