#include "sim.h"
#include "dongle.h"
#include "codexion.h"

int	take_dongle(t_sim *sim, int id, t_dongle *dgl)
{
	while(1)
	{
		pthread_mutex_lock(&dgl->lock);
		if(dgl->is_available && now_ms() >= dgl->cntdwn_until)
		{
			dgl->is_available = 0;
			dgl->owner = id;
			pthread_mutex_unlock(&dgl->lock);
			sim_log(sim, id, "has taken a dongle");
			return (1);
		}
		pthread_mutex_unlock(&dgl->lock);
		usleep(100);
		
		if(sim->stop)
			return (0);
	}
}

void	release_dongle(t_sim *sim, t_dongle *dgl)
{
	pthread_mutex_lock(&dgl->lock);
	dgl->is_available = 1;
	dgl->owner = 0;
	dgl->cntdwn_until = now_ms() + sim->config->dgl_cntdwn;
	pthread_mutex_unlock(&dgl->lock);
}