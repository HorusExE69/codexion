#include "sim.h"
#include "coder.h"
#include "codexion.h"
#include "include.h"


t_sim	*init_sim(t_data *config)
{
	t_sim	*sim;
	int		i;
	
	sim = malloc(sizeof(t_sim));
	if (!sim)
		return (NULL);
	
	sim->config = config;
	sim->stop = 0;
	sim->coders_finished = 0;
	pthread_mutex_init(&sim->finish_lock, NULL);
	sim->start_time = now_ms();
	
	sim->dongles = malloc(sizeof(t_dongle) * config->nb_coders);
	if (!sim->dongles)
	{
		free(sim);
		return (NULL);
	}
	
	i = 0;
	while (i < config->nb_coders)
	{
		pthread_mutex_init(&sim->dongles[i].lock, NULL);
		sim->dongles[i].is_available = 1;
		sim->dongles[i].cntdwn_until = 0;
		sim->dongles[i].owner = 0;
		i++;
	}
	
	sim->coders = malloc(sizeof(t_coder) * config->nb_coders);
	if (!sim->coders)
	{
		free(sim);
		return(NULL);
	}
	
	i = 0;
	while (i < config->nb_coders)
	{
		sim->coders[i].sim = sim;
		sim->coders[i].id = i + 1;
		sim->coders[i].state = STATE_WAITING;
		sim->coders[i].compiles_done = 0;
		sim->coders[i].last_compile_start = 0;
		sim->coders[i].left_dongle = i;
		sim->coders[i].right_dongle = (i + 1) % config->nb_coders;
		if (config->nb_coders == 1)
			sim->coders[i].right_dongle = 0;
		i++;
	}
	
	pthread_mutex_init(&sim->log_lock, NULL);
	
	return (sim);
}

long long	now_ms(void)
{
	struct timespec	ts;
	
	clock_gettime(CLOCK_REALTIME, &ts);
	return ((ts.tv_sec * 1000LL) + (ts.tv_nsec / 1000000LL));
}

void	sim_log(t_sim *sim, int id, char *msg)
{
	long long		ms;
	long long		rel;

	pthread_mutex_lock(&sim->log_lock);
	ms = now_ms();
	rel = ms - sim->start_time;
	__builtin_printf("%lld %d %s\n", rel, id, msg);
	pthread_mutex_unlock(&sim->log_lock);
}

void	*coder_routine(void *arg)
{
	t_coder	*c;
	int		tmp;
	int		d1;
	int		d2;
	
	c = (t_coder *)arg;
	d1 = c->left_dongle;
	d2 = c->right_dongle;
	if (d1 > d2)
	{
		tmp = d1;
		d1 = d2;
		d2 = tmp;
	}
	
	while(!c->sim->stop)
	{
		if (c->last_compile_start > 0 && now_ms() - c->last_compile_start > c->sim->config->tt_burnout)
		{
			c->state = STATE_BURNED;
			sim_log(c->sim, c->id, "burned out");
			c->sim->stop = 1;
			break;
		}
		if (!take_dongle(c->sim, c->id, &c->sim->dongles[d1]))
			break;
		if (!take_dongle(c->sim, c->id, &c->sim->dongles[d2]))
		{
			release_dongle(c->sim, &c->sim->dongles[d1]);
			break;
		}
		c->state = STATE_COMPILING;
		c->last_compile_start = now_ms();
		sim_log(c->sim, c->id, "is compiling");
		usleep(c->sim->config->tt_compil * 1000);
		release_dongle(c->sim, &c->sim->dongles[d1]);
		release_dongle(c->sim, &c->sim->dongles[d2]);
		c->compiles_done++;
		if (c->compiles_done >= c->sim->config->nb_compil)
		{
			pthread_mutex_lock(&c->sim->finish_lock);
			c->state = STATE_FINISHED;
			c->sim->coders_finished++;
			if (c->sim->coders_finished >= c->sim->config->nb_coders)
		        c->sim->stop = 1;
	    	pthread_mutex_unlock(&c->sim->finish_lock);
			break;
		}
		c->state = STATE_DEBUGGING;
		sim_log(c->sim, c->id, "is debugging");
		usleep(c->sim->config->tt_debug * 1000);
		c->state = STATE_REFACTORING;
		sim_log(c->sim, c->id, "is refactoring");
		usleep(c->sim->config->tt_refactor * 1000);
	}
	return (NULL);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;
	int		i;
	
	sim = (t_sim *)arg;
	while (!sim->stop)
	{
		usleep(5000);
		i = 0;
		while (i < sim->config->nb_coders)
		{
			if (sim->coders[i].state != STATE_BURNED &&
				sim->coders[i].state != STATE_COMPILING &&
				sim->coders[i].state != STATE_FINISHED &&
				sim->coders[i].last_compile_start > 0 &&
				now_ms() - sim->coders[i].last_compile_start
				> sim->config->tt_burnout)
			{
				sim->coders[i].state = STATE_BURNED;
				sim_log(sim, sim->coders[i].id, "burned out");
				sim->stop = 1;
				return (NULL);
			}
			i++;
		}
	}
	return (NULL);
}
